#pragma once
#include <glm/glm.hpp>

class ShaderProgram;
class Model;
class Camera;

glm::vec3 CamForwardFromView(const glm::mat4& view);
void DrawConstantColorSphere(ShaderProgram* shader,
                             Model* sphere,
                             Camera* camera,
                             const glm::vec3& position,
                             const glm::vec3& scale,
                             const glm::vec3& color);
