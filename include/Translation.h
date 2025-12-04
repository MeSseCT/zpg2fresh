#pragma once
#include "Transform.h"
#include <glm/glm.hpp>

class Translation : public Transform {
public:
    explicit Translation(const glm::vec3& t) : t_(t) {}
    glm::mat4 matrix() const override;

private:
    glm::vec3 t_;
};
