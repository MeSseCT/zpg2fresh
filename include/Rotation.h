#pragma once
#include "Transform.h"
#include <glm/glm.hpp>

class Rotation : public Transform {
public:
    Rotation(float radians, const glm::vec3& axis) : a_(radians), axis_(axis) {}
    glm::mat4 matrix() const override;

private:
    float a_;
    glm::vec3 axis_;
};
