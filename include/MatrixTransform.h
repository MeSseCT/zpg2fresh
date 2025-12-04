#pragma once
#include "Transform.h"
#include <glm/glm.hpp>

class MatrixTransform : public Transform {
public:
    explicit MatrixTransform(const glm::mat4& m) : M_(m) {}
    glm::mat4 matrix() const override { return M_; }
    void setMatrix(const glm::mat4& m) { M_ = m; }
private:
    glm::mat4 M_;
};
