#include "TargetGame.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cstdio>
#include <cmath>

#include "Scene.h"
#include "Camera.h"
#include "DrawableObject.h"
#include "MatrixTransform.h"
#include "Scale.h"

void TargetGameController::initialize(const TargetGameConfig& config) {
    config_ = config;
    if (!config_.scene || !config_.camera || !config_.shader ||
        !config_.normalModel || !config_.bonusModel) {
        std::fprintf(stderr, "TargetGame: invalid config, missing scene/camera/shader/model.\n");
        return;
    }

    std::random_device rd;
    rng_ = std::mt19937(rd());

    spawnX_             = std::uniform_real_distribution<float>(-5.0f, 5.0f);
    spawnZ_             = std::uniform_real_distribution<float>(-5.0f, 5.0f);
    lifetimeDist_       = std::uniform_real_distribution<float>(1.5f, 3.0f);
    pointCountDist_     = std::uniform_int_distribution<int>(2, 4);
    hopHeightDist_      = std::uniform_real_distribution<float>(0.6f, 1.8f);
    horizOffsetDist_    = std::uniform_real_distribution<float>(-1.0f, 1.0f);
    spawnIntervalDist_  = std::uniform_real_distribution<float>(0.5f, 1.2f);
    bonusChance_        = std::bernoulli_distribution(0.25);

    if (config_.groundModel) {
        auto* ground = new DrawableObject(config_.groundModel, config_.shader);
        ground->setPickable(false);
        ground->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
        ground->setColor(glm::vec3(1.0f));
        ground->addTransform(new Scale(glm::vec3(10.0f, 1.0f, 10.0f)));
        if (config_.groundTexture != 0 && glIsTexture(config_.groundTexture)) {
            ground->setTexture(config_.groundTexture);
            ground->setUVScale(8.0f);
        }
        config_.scene->addObject(ground);
    }

    const int normalCount = 10;
    const int bonusCount  = 6;
    targets_.reserve(normalCount + bonusCount);

    auto createTarget = [&](bool bonusType) {
        Target t{};
        t.bonusType = bonusType;
        t.object = new DrawableObject(
            bonusType ? config_.bonusModel : config_.normalModel,
            config_.shader);

        t.object->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
        t.object->setColor(glm::vec3(1.0f));
        t.object->setPickable(false);

        if (bonusType) {
            if (config_.bonusTexture != 0 && glIsTexture(config_.bonusTexture)) {
                t.object->setTexture(config_.bonusTexture);
            }
        } else {
            if (config_.normalTexture != 0 && glIsTexture(config_.normalTexture)) {
                t.object->setTexture(config_.normalTexture);
            }
        }

        glm::mat4 M(1.0f);
        M = glm::translate(M, glm::vec3(0.0f, -1000.0f, 0.0f));
        float scale = bonusType ? 0.7f : 0.5f;
        M = glm::scale(M, glm::vec3(scale));

        t.transform = new MatrixTransform(M);
        t.object->addTransform(t.transform);

        config_.scene->addObject(t.object);
        targets_.push_back(t);
    };

    for (int i = 0; i < normalCount; ++i) createTarget(false);
    for (int i = 0; i < bonusCount;  ++i) createTarget(true);

    spawnTimer_ = 0.0f;
    nextSpawnInterval_ = spawnIntervalDist_(rng_);
    score_ = 0;
    initialized_ = true;
}

void TargetGameController::update(float dt) {
    if (!initialized_) return;
    spawnTimer_ += dt;
    if (spawnTimer_ >= nextSpawnInterval_) {
        spawnTimer_ = 0.0f;
        nextSpawnInterval_ = spawnIntervalDist_(rng_);
        spawnTarget();
    }

    for (auto& t : targets_) {
        if (t.active) {
            updateTarget(t, dt);
        }
    }
}

void TargetGameController::spawnTarget() {
    bool wantBonus = bonusChance_(rng_);
    Target* slot = nullptr;
    for (auto& t : targets_) {
        if (!t.active && t.bonusType == wantBonus) {
            slot = &t;
            break;
        }
    }
    if (!slot) {
        for (auto& t : targets_) {
            if (!t.active) {
                slot = &t;
                break;
            }
        }
    }
    if (!slot) return; // all targets are currently active -- skip spawn

    slot->active = true;                        // mark target as active so it is updated and pickable
    slot->age = 0.0f;                           
    slot->totalLifetime = lifetimeDist_(rng_);  
    slot->currentSegment = 0;                  
    slot->segmentTime = 0.0f;                   

    glm::vec3 start(spawnX_(rng_), 0.0f, spawnZ_(rng_));
    randomizePath(*slot, start, slot->totalLifetime);

    slot->object->setPickable(true);
}

void TargetGameController::randomizePath(Target& t, const glm::vec3& start, float lifetime) {
    int n = pointCountDist_(rng_); // draw random number of control points (2–4)
    if (n < 2) n = 2;              // clamp lower bound
    if (n > 4) n = 4;              // clamp upper bound

    t.numPoints = n;               // remember how many points this path uses
    t.points[0] = start; 

    for (int i = 1; i < n - 1; ++i) {

        float h = hopHeightDist_(rng_);
        glm::vec3 offset(horizOffsetDist_(rng_), h, horizOffsetDist_(rng_));
        t.points[i] = t.points[i - 1] + offset;
    }
    t.points[n - 1] = start + glm::vec3(horizOffsetDist_(rng_) * 1.5f, 0.0f,
                                        horizOffsetDist_(rng_) * 1.5f);

    float perSegment = lifetime / static_cast<float>(n - 1);
    t.segmentDuration = perSegment;
}

void TargetGameController::updateTarget(Target& t, float dt) {
    if (!t.active || t.numPoints < 2) return;

    t.age += dt;
    t.segmentTime += dt;

    // step through polyline segments when current segment time is exhausted.
    while (t.segmentTime >= t.segmentDuration && t.currentSegment < t.numPoints - 1) {
        t.segmentTime -= t.segmentDuration;
        t.currentSegment++;
    }

    if (t.currentSegment >= t.numPoints - 1) {
        // target reached the end of its path and despawns.
        deactivateTarget(t);
        return;
    }

    float alpha = t.segmentTime / t.segmentDuration;
    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;

    const glm::vec3& p0 = t.points[t.currentSegment];       // segment start point
    const glm::vec3& p1 = t.points[t.currentSegment + 1];   // segment end point
    glm::vec3 pos = (1.0f - alpha) * p0 + alpha * p1;       // parametric position on current polyline segment

    glm::mat4 M(1.0f);
    M = glm::translate(M, pos);
    float scale = t.bonusType ? 0.7f : 0.5f;
    M = glm::scale(M, glm::vec3(scale));
    t.transform->setMatrix(M);
}

void TargetGameController::deactivateTarget(Target& t) {
    t.active = false;
    t.object->setPickable(false);
    glm::mat4 M(1.0f);
    M = glm::translate(M, glm::vec3(0.0f, -1000.0f, 0.0f));
    float scale = t.bonusType ? 0.7f : 0.5f;
    M = glm::scale(M, glm::vec3(scale));
    t.transform->setMatrix(M);
}

TargetGameController::Target* TargetGameController::findTargetByObject(DrawableObject* obj) {
    if (!obj) return nullptr;
    for (auto& t : targets_) {
        if (t.object == obj) return &t;
    }
    return nullptr;
}

void TargetGameController::handleHit(DrawableObject* hit) {
    Target* t = findTargetByObject(hit);
    if (!t || !t->active) return;

    if (t->bonusType) score_ += 3;
    else score_ += 1;

    std::printf("Score: %d\n", score_);  
    deactivateTarget(*t);
}

void TargetGameController::handleMouseButton(int button, int action, int mods,
                                             double x, double y) {
    (void)mods;
    if (!initialized_) return;
    if (!config_.window || !config_.scene || !config_.camera) return;
    if (action != GLFW_PRESS || button != GLFW_MOUSE_BUTTON_LEFT) return;

    int fbw = 0, fbh = 0;
    int ww = 0, wh = 0;
    glfwGetFramebufferSize(config_.window, &fbw, &fbh);
    glfwGetWindowSize(config_.window, &ww, &wh);

    const double sx = (ww > 0) ? static_cast<double>(fbw) / static_cast<double>(ww) : 1.0;
    const double sy = (wh > 0) ? static_cast<double>(fbh) / static_cast<double>(wh) : 1.0;
    int px = static_cast<int>(std::llround(x * sx));
    int py = static_cast<int>(std::llround(y * sy));
    const int ry = (fbh > 0) ? (fbh - 1 - py) : 0;

    GLuint index = 0;
    // Use stencil buffer index written during Scene::render().
    glReadBuffer(GL_FRONT);
    glReadPixels(px, ry, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

    if (index == 0) {
        std::printf("Miss. Score unchanged: %d\n", score_);
        return;
    }

    const size_t i = static_cast<size_t>(index - 1);
    DrawableObject* hit = config_.scene->objectAt(i);
    if (!hit) return;

    handleHit(hit);
}
