#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <GL/glew.h>

class Scene;
class ShaderProgram;
class Model;
class Light;
class Camera;
class DrawableObject;

struct ForestSceneConfig {
    Scene* scene = nullptr;
    Camera* camera = nullptr;
    Light* sharedLight = nullptr;
    ShaderProgram* vegetationShader = nullptr;
    ShaderProgram* groundShader = nullptr;
    ShaderProgram* basicShader = nullptr;
    Model* treeModel = nullptr;
    Model* bushModel = nullptr;
    Model* plainModel = nullptr;
    Model* sphereModel = nullptr;
    Model* shrekModel = nullptr;
    Model* fionaModel = nullptr;
    Model* toiletModel = nullptr;
    Model* monkModel = nullptr;
    GLuint grassTexture = 0;
    GLuint shrekTexture = 0;
    GLuint fionaTexture = 0;
    GLuint toiletTexture = 0;
    GLuint monkTexture = 0;
    int fireflyCount = 16;
};

class ForestSceneController {
public:
    ForestSceneController() = default;
    ~ForestSceneController();

    void initialize(const ForestSceneConfig& config);
    void update(float dt);
    void render(bool flashlightOn);
    void shutdown();

private:
    struct Firefly {
        glm::vec3 pos;
        glm::vec3 vel;
        float phase = 0.0f;
        Light* light = nullptr;
    };

    void buildGround();
    void populateVegetation();
    void placeCharacters();
    void initFireflies(int count);
    void updateFireflies(float dt);
    void uploadForestLighting(bool flashlightOn);
    void setupGroundShader();
    void drawMoon() const;
    void drawFireflies();

    ForestSceneConfig config_{};
    DrawableObject* ground_ = nullptr;
    std::vector<DrawableObject*> vegetation_;
    std::vector<DrawableObject*> characters_;
    std::vector<Firefly> fireflies_;
};
