#pragma once

#include <vector>
#include <random>
#include <glm/glm.hpp>
#include <GL/glew.h>

class Scene;
class Camera;
class Model;
class ShaderProgram;
class DrawableObject;
class MatrixTransform;
struct GLFWwindow;

struct TargetGameConfig {
    Scene* scene = nullptr;
    Camera* camera = nullptr;
    GLFWwindow* window = nullptr;

    ShaderProgram* shader = nullptr;
    Model* normalModel = nullptr;
    Model* bonusModel = nullptr;
    Model* groundModel = nullptr;
    GLuint groundTexture = 0;
    GLuint normalTexture = 0;
    GLuint bonusTexture = 0;
};

class TargetGameController {
public:
    void initialize(const TargetGameConfig& config);
    void update(float dt);

    void handleMouseButton(int button, int action, int mods, double x, double y);

    int score() const { return score_; }

private:
    struct Target {
        DrawableObject* object = nullptr;
        MatrixTransform* transform = nullptr;
        bool active = false;
        bool bonusType = false;

        float totalLifetime = 0.0f;
        float age = 0.0f;

        glm::vec3 points[4];      // control points P0..Pn of polyline path
        int numPoints = 0;        // number of valid points in 'points'
        int currentSegment = 0;   // which segment [Pi, Pi+1] we are on
        float segmentTime = 0.0f; // time spent on current segment
        float segmentDuration = 1.0f; // time allotted per segment (parametrization)
    };

    TargetGameConfig config_{};
    std::vector<Target> targets_; // pooled targets reused across the whole game

    bool initialized_ = false;
    int score_ = 0;

    float spawnTimer_ = 0.0f;
    float nextSpawnInterval_ = 0.8f;

    std::mt19937 rng_;
    std::uniform_real_distribution<float> spawnX_;
    std::uniform_real_distribution<float> spawnZ_;
    std::uniform_real_distribution<float> lifetimeDist_;
    std::uniform_int_distribution<int> pointCountDist_;
    std::uniform_real_distribution<float> hopHeightDist_;
    std::uniform_real_distribution<float> horizOffsetDist_;
    std::uniform_real_distribution<float> spawnIntervalDist_;
    std::bernoulli_distribution bonusChance_;

    void spawnTarget();
    void randomizePath(Target& t, const glm::vec3& start,
                       float lifetime);
    void updateTarget(Target& t, float dt);
    void deactivateTarget(Target& t);

    Target* findTargetByObject(DrawableObject* obj);
    void handleHit(DrawableObject* hit);
};
