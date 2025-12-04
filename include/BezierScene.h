#pragma once

#include <glm/glm.hpp>
#include <GL/glew.h>
#include <vector>

class Scene;
class Camera;
class ShaderProgram;
class Model;
class DrawableObject;
class BezierSplineTransform;
struct GLFWwindow;

struct BezierSceneConfig {
    Scene* scene = nullptr;
    Camera* camera = nullptr;
    ShaderProgram* shader = nullptr;
    Model* vehicleModel = nullptr;
    Model* groundModel = nullptr;
    Model* pointModel = nullptr;
    GLuint groundTexture = 0;
    GLFWwindow* window = nullptr;
};

class BezierSceneController {
public:
    void initialize(const BezierSceneConfig& cfg);
    void update(float dt);
    void render();
    void handleMouseButton(int button, int action, int mods, double x, double y);
    void resetUserCurve();

private:
    BezierSceneConfig cfg_{};
    DrawableObject* vehicle_ = nullptr;
    DrawableObject* ground_ = nullptr;
    BezierSplineTransform* pathTransform_ = nullptr; // owned by vehicle_

    std::vector<glm::vec3> controlPoints_;
    std::vector<DrawableObject*> markers_;

    std::vector<glm::vec3> defaultCurve() const;
    void setCurve(const std::vector<glm::vec3>& pts);
    void rebuildPath();
    void clearMarkers();
    void addMarker(const glm::vec3& p);
};
