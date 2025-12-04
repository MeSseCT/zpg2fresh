#include "Rotation.h"
#include <glm/gtc/matrix_transform.hpp>

glm::mat4 Rotation::matrix() const {
    return glm::rotate(glm::mat4(1.f), a_, axis_);
}
