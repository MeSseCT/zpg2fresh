#include "ForestScene.h"

#include "Scene.h"
#include <GL/glew.h>
#include "ShaderProgram.h"
#include "Model.h"
#include "DrawableObject.h"
#include "Translation.h"
#include "Scale.h"
#include "Rotation.h"
#include "Light.h"
#include "Camera.h"
#include "RenderUtils.h"

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm>
#include <random>
#include <cmath>
#include <cstdio>
#include <string>
#include <glm/gtc/matrix_transform.hpp>

namespace {
const glm::vec3 kDirDirection = glm::normalize(glm::vec3(-0.25f, -1.0f, -0.12f));
// night - dim, cool directional ligh
const glm::vec3 kDirColor     = glm::vec3(0.52f, 0.36f, 0.50f) * 0.06f;
// moving skylight off the center
const glm::vec3 kSkyLightPos  = glm::vec3(-10.0f, 12.0f, -6.0f);
}

ForestSceneController::~ForestSceneController() {
    shutdown();
}

void ForestSceneController::initialize(const ForestSceneConfig& config) {
    config_ = config;
    buildGround();
    populateVegetation();
    placeCharacters();
    initFireflies(config_.fireflyCount);
}

void ForestSceneController::update(float dt) {
    updateFireflies(dt);
}

void ForestSceneController::render(bool flashlightOn) {
    if (!config_.scene || !config_.camera) return;

    glm::vec3 prevLightPos(0.0f);
    bool restoreLight = false;
    if (config_.sharedLight) {
        prevLightPos = config_.sharedLight->position();
        config_.sharedLight->setPosition(kSkyLightPos);
        restoreLight = true;
    }

    uploadForestLighting(flashlightOn);
    setupGroundShader();
    config_.scene->render();
    drawFireflies();

    if (restoreLight && config_.sharedLight) {
        config_.sharedLight->setPosition(prevLightPos);
    }
}

void ForestSceneController::shutdown() {
    fireflies_.clear();
}

void ForestSceneController::buildGround() {
    if (!config_.scene || !config_.plainModel || !config_.groundShader) return;

    ground_ = new DrawableObject(config_.plainModel, config_.groundShader);
    ground_->setPickable(false); // ground  not   pickable
    ground_->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
    ground_->setColor(glm::vec3(1.0f));
    ground_->addTransform(new Scale(glm::vec3(60.0f, 1.0f, 60.0f)));
    if (config_.grassTexture != 0 && glIsTexture(config_.grassTexture)) {
        ground_->setTexture(config_.grassTexture);
        ground_->setUVScale(24.0f); // 
    } else {
        fprintf(stderr, "ForestScene: grass texture invalid (id=%u)\n", config_.grassTexture);
    }
    // material
    ground_->setMaterial(Material{1.0f, 1.0f, 0.15f, 24.0f});
    config_.scene->addObject(ground_);
}

void ForestSceneController::populateVegetation() {
    if (!config_.scene || !config_.vegetationShader) return;

    std::mt19937 rng(1337);
    std::uniform_real_distribution<float> P(-25.f, 25.f), S(0.6f, 1.6f), R(0.f, 1.f);

    for (int i = 0; i < 100; ++i) {
        auto* t = new DrawableObject(config_.treeModel, config_.vegetationShader);
        t->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
        glm::vec3 brown(0.36f, 0.25f, 0.12f), green(0.12f, 0.38f, 0.16f);
        float k = 0.25f + 0.75f * R(rng);
        t->setColor(brown * (1.0f - k) + green * k);
        t->addTransform(new Translation(glm::vec3(P(rng), 0, P(rng))));
        t->addTransform(new Scale(glm::vec3(S(rng))));
        vegetation_.push_back(t);
        config_.scene->addObject(t);
    }

    for (int i = 0; i < 100; ++i) {
        auto* b = new DrawableObject(config_.bushModel, config_.vegetationShader);
        b->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
        glm::vec3 green(0.15f, 0.65f, 0.20f), yellow(0.85f, 0.85f, 0.25f);
        float k = 0.2f + 0.8f * R(rng);
        b->setColor(green * (1.0f - k) + yellow * k);
        b->addTransform(new Translation(glm::vec3(P(rng), 0, P(rng))));
        b->addTransform(new Scale(glm::vec3(S(rng) * 0.7f)));
        vegetation_.push_back(b);
        config_.scene->addObject(b);
    }
}

void ForestSceneController::placeCharacters() {
    if (!config_.scene) return;
    ShaderProgram* characterShader = config_.vegetationShader ? config_.vegetationShader
                                                              : config_.groundShader;

    auto createCharacter = [&](Model* model,
                               GLuint texture,
                               const glm::vec3& pos,
                               const glm::vec3& scale,
                               float rotationY,
                               const glm::vec3& tint) {
        if (!model) return;
        auto* character = new DrawableObject(model, characterShader);
        character->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
        character->setColor(tint);
        character->addTransform(new Translation(pos));
        if (rotationY != 0.0f) {
            character->addTransform(new Rotation(rotationY, glm::vec3(0, 1, 0)));
        }
        character->addTransform(new Scale(scale));
        if (texture != 0 && glIsTexture(texture)) {
            character->setTexture(texture);
        } else if (texture != 0) {
            fprintf(stderr, "ForestScene: texture id %u invalid for character\n", texture);
        }
        characters_.push_back(character);
        config_.scene->addObject(character);
    };

    createCharacter(config_.shrekModel,  config_.shrekTexture,  {-8.0f, 0.0f, -6.0f}, glm::vec3(0.45f), glm::pi<float>() / 4.0f, glm::vec3(1.0f));
    createCharacter(config_.fionaModel,  config_.fionaTexture,  {-5.5f, 0.0f, -5.0f}, glm::vec3(0.45f), glm::pi<float>() / 3.0f, glm::vec3(1.0f));
    createCharacter(config_.toiletModel, config_.toiletTexture, {-10.0f, 0.0f, -9.5f}, glm::vec3(0.9f), glm::pi<float>() / 6.0f, glm::vec3(1.0f));
    createCharacter(config_.monkModel, config_.monkTexture, {-2.0f, 0.0f, -4.5f}, glm::vec3(0.65f), glm::pi<float>() / 3.0f, glm::vec3(1.0f));

}   

void ForestSceneController::initFireflies(int count) {
    fireflies_.clear();
    fireflies_.reserve(count);

    std::mt19937 rng(42);
    std::uniform_real_distribution<float> RX(-20.f, 20.f), RZ(-20.f, 20.f),
        RY(0.8f, 2.0f), RV(-0.6f, 0.6f), PH(0, 6.28318f);
    for (int i = 0; i < count; ++i) {
        Firefly f{};
        f.pos = glm::vec3(RX(rng), RY(rng), RZ(rng));
        f.vel = glm::vec3(RV(rng), RV(rng) * 0.3f, RV(rng));
        f.phase = PH(rng);
        fireflies_.push_back(f);
    }
}

void ForestSceneController::updateFireflies(float dt) {
    for (auto& f : fireflies_) {
        f.phase += dt * 2.2f;
        float wobble = 0.6f + 0.4f * std::sin(f.phase * 1.7f);
        glm::vec3 jitter(std::sin(f.phase * 2.1f), std::sin(f.phase * 2.7f), std::cos(f.phase * 1.9f));
        glm::vec3 v = f.vel * wobble + 0.25f * jitter;
        f.pos += v * dt;
        if (f.pos.x < -25) { f.pos.x = -25; f.vel.x *= -1; }
        if (f.pos.x > 25)  { f.pos.x = 25;  f.vel.x *= -1; }
        if (f.pos.z < -25) { f.pos.z = -25; f.vel.z *= -1; }
        if (f.pos.z > 25)  { f.pos.z = 25;  f.vel.z *= -1; }
        if (f.pos.y < 0.8f) { f.pos.y = 0.8f; f.vel.y = std::abs(f.vel.y); }
        if (f.pos.y > 2.0f) { f.pos.y = 2.0f; f.vel.y = -std::abs(f.vel.y); }
    }
}

void ForestSceneController::uploadForestLighting(bool flashlightOn) {
    if (!config_.camera) return;

    std::vector<ShaderProgram*> targets;
    if (config_.vegetationShader) targets.push_back(config_.vegetationShader);
    if (config_.groundShader && config_.groundShader != config_.vegetationShader)
        targets.push_back(config_.groundShader);
    if (targets.empty()) return;

    Camera* cam = config_.camera;

    struct FF { float d2; glm::vec3 pos; };
    std::vector<FF> nearest;
    nearest.reserve(fireflies_.size());
    const glm::vec3 eye = cam->position();
    for (auto& f : fireflies_) {
        float d2 = glm::dot(f.pos - eye, f.pos - eye);
        nearest.push_back({d2, f.pos});
    }
    std::sort(nearest.begin(), nearest.end(),
              [](const FF& a, const FF& b){ return a.d2 < b.d2; });

    const int MAX_POINT = 8;
    const bool hasSkyLight = (config_.sharedLight != nullptr);
    const int availableForFireflies = hasSkyLight ? std::max(0, MAX_POINT - 1) : MAX_POINT;
    const int fireflyCount = std::min(static_cast<int>(nearest.size()), availableForFireflies);
    const int totalPoints = fireflyCount + (hasSkyLight ? 1 : 0);

    std::vector<glm::vec3> pointPos(totalPoints);
    std::vector<glm::vec3> pointColor(totalPoints);
    std::vector<glm::vec3> pointAtten(totalPoints);

    const glm::vec3 baseCol = glm::vec3(1.00f, 0.95f, 0.70f);
    const float intensity = 0.85f;
    const glm::vec3 atten = glm::vec3(1.0f, 1.2f, 3.2f);

    for (int i = 0; i < fireflyCount; ++i) {
        pointPos[i]   = nearest[i].pos;
        pointColor[i] = baseCol * intensity;
        pointAtten[i] = atten;
    }

    if (hasSkyLight) {
        const int idx = fireflyCount;
        const glm::vec3 skyPos = config_.sharedLight ? config_.sharedLight->position() : kSkyLightPos;
        pointPos[idx]   = skyPos;
        // Moon/sky light: dimmer and smaller area
        pointColor[idx] = glm::vec3(0.85f, 0.85f, 1.0f) * 0.8f;
        pointAtten[idx] = glm::vec3(1.0f, 0.6f, 0.30f);
    }

    const glm::mat4 view = cam->viewMatrix();
    const glm::mat4 proj = cam->projectionMatrix();
    const glm::vec3 spotPos = cam->position();
    const glm::vec3 spotDir = CamForwardFromView(view);
    const glm::vec2 spotCut = glm::vec2(std::cos(glm::radians(9.0f)),
                                        std::cos(glm::radians(13.0f)));
    const glm::vec3 spotColor = glm::vec3(1.0f, 0.98f, 0.92f);
    const glm::vec3 spotAtt   = glm::vec3(1.0f, 0.06f, 0.02f);

    for (auto* shader : targets) {
        shader->use();
        shader->send("viewMatrix", view);
        shader->send("projectionMatrix", proj);
        shader->send("viewPosition", eye);
        shader->send("ambientColor", glm::vec3(0.120f, 0.1230f, 0.128f));

        // directional light
        shader->send("dirLight.direction", kDirDirection);
        shader->send("dirLight.color", kDirColor);

        // point lights (fireflies + optional skylight)
        shader->send("numPoints", totalPoints);
        for (int i = 0; i < totalPoints; ++i) {
            const std::string base = "pointLights[" + std::to_string(i) + "]";
            shader->send(base + ".position", pointPos[i]);
            shader->send(base + ".color", pointColor[i]);
            shader->send(base + ".attenuation", pointAtten[i]);
        }

        // flashlight as a spot light
        shader->send("spotLight.enabled", flashlightOn ? 1 : 0);
        if (flashlightOn) {
            shader->send("spotLight.position", spotPos);
            shader->send("spotLight.direction", spotDir);
            shader->send("spotLight.cutoff", spotCut);
            shader->send("spotLight.color", spotColor);
            shader->send("spotLight.attenuation", spotAtt);
        }
    }
}

void ForestSceneController::setupGroundShader() {
    if (!config_.groundShader || !config_.camera) return;
    if (config_.groundShader == config_.vegetationShader) return;
    auto* shader = config_.groundShader;
    Camera* cam = config_.camera;

    shader->use();
    shader->send("viewMatrix", cam->viewMatrix());
    shader->send("projectionMatrix", cam->projectionMatrix());
    shader->send("viewPosition", cam->position());
    if (config_.sharedLight) shader->send("lightPosition", config_.sharedLight->position());
    shader->send("ambientColor", glm::vec3(0.18f));
    shader->send("uvScale", 24.0f);
}

void ForestSceneController::drawFireflies() {
    if (!config_.basicShader || !config_.sphereModel || !config_.camera) return;
    for (const auto& f : fireflies_) {
        DrawConstantColorSphere(config_.basicShader, config_.sphereModel, config_.camera,
                                f.pos, glm::vec3(0.03f), glm::vec3(0.7f, 0.7f, 0.6f));
    }
}
