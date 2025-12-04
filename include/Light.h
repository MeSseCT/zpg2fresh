#pragma once
#include <glm/glm.hpp>
#include "Observer.h"

class ShaderProgram; // fwd

class Light : public Observable {
public:
    Light() = default;

    // observers: shaders that want to receive light changes
    void attach(ShaderProgram* sp);
    void detach(ShaderProgram* sp);

    // position (world space)
    void setPosition(const glm::vec3& p) { position_ = p; notifyObservers(); }
    const glm::vec3& position() const { return position_; }

private:
    glm::vec3 position_{0.0f, 0.0f, 0.0f};
};
