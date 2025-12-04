#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Observer.h"

class Camera : public Observable {
    // state
    glm::vec3 eye_ { 0.0f, 1.7f, 5.0f };
    float yaw_   = -90.0f; // deg (φ)
    float pitch_ =   0.0f; // deg (α)
    glm::vec3 up_   { 0.0f, 1.0f, 0.0f };

    float fovDeg_ = 60.0f;
    float aspect_ = 16.0f/9.0f;
    float near_   = 0.1f;
    float far_    = 100.0f;

    glm::vec3 forward_ { 0.0f, 0.0f, -1.0f };

    // rmb look (handled by Controller)

    void updateForward();

public:
    // observer 
    using Observable::attach;
    using Observable::detach;

    // movement
    void moveForward(float d);
    void moveRight(float d);
    void moveUp(float d);
    void moveLeft(float d);

    
    void addYawPitch(float dx, float dy, float sensitivity = 0.1f);

    // projection
    void setAspect(float a);
    void setFov(float fovDeg);
    void setPerspective(float fovDeg, float zn, float zf) { fovDeg_ = fovDeg; near_ = zn; far_ = zf; notifyObservers(); }

    void setPosition(const glm::vec3& e);
    void lookAt(const glm::vec3& target);


    // rmb (handled by Controller)

    // matrices accessors
    const glm::vec3& position() const { return eye_; }
    glm::mat4 viewMatrix() const { return glm::lookAt(eye_, eye_ + forward_, up_); }
    glm::mat4 projectionMatrix() const { return glm::perspective(glm::radians(fovDeg_), aspect_, near_, far_); }
};
