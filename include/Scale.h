#pragma once
#include "Transform.h"
#include <glm/glm.hpp>

class Scale : public Transform {
public:
    explicit Scale(const glm::vec3& s) : s_(s) {}
    glm::mat4 matrix() const override;

private:
    glm::vec3 s_;
};
