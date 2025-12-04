#include "BezierScene.h"

#include "Scene.h"
#include "Camera.h"
#include "DrawableObject.h"
#include "BezierSpline.h"
#include "ShaderProgram.h"
#include "Scale.h"
#include "Translation.h"
#include "Material.h"

void BezierSceneController::initialize(const BezierSceneConfig& cfg) {
    cfg_ = cfg;
    if (!cfg_.scene || !cfg_.camera || !cfg_.shader || !cfg_.vehicleModel) return;

    if (cfg_.groundModel && cfg_.shader) {
        ground_ = new DrawableObject(cfg_.groundModel, cfg_.shader);
        ground_->setPickable(false);
        ground_->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
        ground_->setColor(glm::vec3(1.0f));
        ground_->setMaterial(Material{0.8f, 0.9f, 0.05f, 8.0f});
        ground_->addTransform(new Scale(glm::vec3(50.0f, 1.0f, 50.0f)));
        if (cfg_.groundTexture != 0) {
            ground_->setTexture(cfg_.groundTexture);
            ground_->setUVScale(32.0f);
        }
        cfg_.scene->addObject(ground_);
    }

    setCurve(defaultCurve());

    vehicle_ = new DrawableObject(cfg_.vehicleModel, cfg_.shader);
    vehicle_->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
    vehicle_->setColor(glm::vec3(0.90f, 0.18f, 0.22f));
    vehicle_->setMaterial(Material{0.22f, 0.88f, 0.95f, 64.0f});

    pathTransform_ = new BezierSplineTransform(controlPoints_);
    pathTransform_->setSpeed(0.10f);
    vehicle_->addTransform(pathTransform_);
    vehicle_->addTransform(new Scale(glm::vec3(0.04f)));
    cfg_.scene->addObject(vehicle_);
    rebuildPath();

    cfg_.camera->setPosition(glm::vec3(-8.0f, 9.0f, 20.0f));
    cfg_.camera->lookAt(glm::vec3(0.0f, 0.0f, 0.0f));
}

void BezierSceneController::update(float dt) {
    if (pathTransform_) pathTransform_->advance(dt);
}

void BezierSceneController::render() {
    if (cfg_.shader && cfg_.camera) {
        cfg_.shader->use();
        cfg_.shader->send("viewMatrix", cfg_.camera->viewMatrix());
        cfg_.shader->send("projectionMatrix", cfg_.camera->projectionMatrix());
        cfg_.shader->send("viewPosition", cfg_.camera->position());

        const glm::vec3 dirDir = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.2f));
        cfg_.shader->send("ambientColor", glm::vec3(0.12f, 0.12f, 0.14f));
        cfg_.shader->send("dirLight.direction", dirDir);
        cfg_.shader->send("dirLight.color", glm::vec3(0.8f) * 0.55f);
        cfg_.shader->send("numPoints", 0);
        cfg_.shader->send("spotLight.enabled", 0);
    }
    if (cfg_.scene) cfg_.scene->render();
}

void BezierSceneController::resetUserCurve() {
    setCurve(defaultCurve());
}

std::vector<glm::vec3> BezierSceneController::defaultCurve() const {
    glm::vec3 A(-8.0f, 0.0f, -6.0f);
    glm::vec3 B(-2.0f, 0.0f, 10.0f);
    glm::vec3 C(6.0f, 0.0f, 10.0f);
    glm::vec3 D(10.0f, 0.0f, -4.0f);
    return {A, B, C, D};
}

void BezierSceneController::setCurve(const std::vector<glm::vec3>& pts) {
    clearMarkers();
    controlPoints_ = pts;
    for (const auto& p : controlPoints_) addMarker(p);
    rebuildPath();
}

void BezierSceneController::rebuildPath() {
    if (!pathTransform_) return;
    pathTransform_->setControlPoints(controlPoints_);
    pathTransform_->setLoop(false);
    pathTransform_->setT(0.0f);
}

void BezierSceneController::clearMarkers() {
    if (!cfg_.scene) { markers_.clear(); return; }
    for (auto* m : markers_) {
        cfg_.scene->removeObject(m);
    }
    markers_.clear();
}

void BezierSceneController::addMarker(const glm::vec3& p) {
    if (!cfg_.scene || !cfg_.pointModel || !cfg_.shader) return;
    auto* marker = new DrawableObject(cfg_.pointModel, cfg_.shader);
    marker->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
    marker->setColor(glm::vec3(0.15f, 0.65f, 1.0f));
    marker->addTransform(new Translation(p));
    marker->addTransform(new Scale(glm::vec3(0.18f)));
    marker->setMaterial(Material{0.25f, 0.85f, 0.6f, 24.0f});
    cfg_.scene->addObject(marker);
    markers_.push_back(marker);
}

void BezierSceneController::handleMouseButton(int button, int action, int mods, double x, double y) {
    (void)button; (void)action; (void)mods; (void)x; (void)y;
}
