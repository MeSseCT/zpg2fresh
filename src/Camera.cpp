#include "Camera.h"
#include <algorithm>
#include <cmath>

static inline float clampf(float v, float lo, float hi) {
    return std::max(lo, std::min(hi, v));
}

void Camera::updateForward() {
    float yawRad   = glm::radians(yaw_);
    float pitchRad = glm::radians(clampf(pitch_, -89.0f, 89.0f));

    float x = std::cos(pitchRad) * std::cos(yawRad);
    float y = std::sin(pitchRad);
    float z = std::cos(pitchRad) * std::sin(yawRad);

    forward_ = glm::normalize(glm::vec3(x, y, z));
    notifyObservers();
}

void Camera::moveForward(float d) { eye_ += forward_ * d; notifyObservers(); }
void Camera::moveRight(float d)   { eye_ += glm::normalize(glm::cross(forward_, up_)) * d; notifyObservers(); }
void Camera::moveUp(float d)      { eye_ += up_ * d; notifyObservers(); }
void Camera::moveLeft(float d)   { eye_ += glm::normalize(glm::cross(forward_, up_)) * d; notifyObservers(); }

void Camera::addYawPitch(float dx, float dy, float sens) {
    yaw_   += dx * sens;
    pitch_ -= dy * sens; // invert Y
    if (yaw_ > 360.f) yaw_ -= 360.f;
    if (yaw_ <   0.f) yaw_ += 360.f;
    updateForward();
}

void Camera::setAspect(float a) {
    aspect_ = (a <= 0.0f) ? (16.0f/9.0f) : a;
    notifyObservers();
}

void Camera::setFov(float fovDeg) {
    fovDeg_ = clampf(fovDeg, 30.0f, 120.0f);
    notifyObservers();
}

void Camera::setPosition(const glm::vec3& e) {
    eye_ = e;
    notifyObservers();
}
void Camera::lookAt(const glm::vec3& target) {
    forward_ = glm::normalize(target - eye_);
    notifyObservers();
}
