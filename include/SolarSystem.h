#pragma once
#include <glm/glm.hpp>
#include <GL/glew.h>

class Model;
class ShaderProgram;
class Light;
class Camera;

struct SolarSystemConfig {
    Model* planetModel = nullptr;
    Model* loginModel = nullptr;
    ShaderProgram* shader = nullptr;
    Light* light = nullptr;
    Camera* camera = nullptr;
    GLuint sunTex = 0;
    GLuint moonTex = 0;
    GLuint mercuryTex = 0;
    GLuint venusTex = 0;
    GLuint earthTex = 0;
    GLuint marsTex = 0;
    GLuint jupiterTex = 0;
    GLuint saturnTex = 0;
    GLuint uranusTex = 0;
    GLuint neptuneTex = 0;
};

class SolarSystemController {
public:
    void initialize(const SolarSystemConfig& cfg);
    void update(float dt);
    void render();

    bool initialized() const { return initialized_; }

private:
    struct Planet {
        const char* name = nullptr;
        float radius = 1.0f;
        float orbitRadius = 0.0f;
        float spinSpeed = 0.0f;
        float orbitSpeed = 0.0f;
        glm::vec3 color{1.0f, 1.0f, 1.0f};
        GLuint textureId = 0;
        Model* mesh = nullptr;
        Planet* parent = nullptr;

        glm::mat4 modelMatrix{1.0f};
        float spinAngle = 0.0f;
        float orbitAngle = 0.0f;
        float emissive = 0.0f;
    };

    void setPhongCommon();
    void drawBody(const Planet& p);
    void advancePlanets(float dt);
    void computeMatrices();

    SolarSystemConfig cfg_{};
    bool initialized_ = false;

    Planet sun_;
    Planet mercury_;
    Planet venus_;
    Planet earth_;
    Planet mars_;
    Planet jupiter_;
    Planet saturn_;
    Planet uranus_;
    Planet neptune_;

    Planet moon_;
    Planet login_;
    Planet phobos_;
    Planet deimos_;

    Planet io_, europa_, ganymede_, callisto_, amalthea_;
};
