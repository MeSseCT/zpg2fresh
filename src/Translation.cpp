#include "Translation.h"
#include <glm/gtc/matrix_transform.hpp>

glm::mat4 Translation::matrix() const {
    return glm::translate(glm::mat4(1.f), t_);
}
