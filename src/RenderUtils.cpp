#include "RenderUtils.h"

#include "ShaderProgram.h"
#include "Model.h"
#include "Camera.h"

#include <GL/glew.h>
#include <glm/gtc/matrix_transform.hpp>

glm::vec3 CamForwardFromView(const glm::mat4& V) {
    glm::mat4 invV = glm::inverse(V);
    glm::vec3 f = glm::vec3(invV * glm::vec4(0, 0, -1, 0));
    return glm::normalize(f);
}

void DrawConstantColorSphere(ShaderProgram* shader,
                             Model* sphere,
                             Camera* camera,
                             const glm::vec3& position,
                             const glm::vec3& scale,
                             const glm::vec3& color) {
    if (!shader || !sphere || !camera) return;

    shader->use();
    shader->send("viewMatrix", camera->viewMatrix());
    shader->send("projectionMatrix", camera->projectionMatrix());
    shader->send("uColorFromNormal", 0);
    sphere->bind();

    glVertexAttrib3f(1, color.r, color.g, color.b);
    glm::mat4 M(1.0f);
    M = glm::translate(M, position);
    M = glm::scale(M, scale);
    shader->send("modelMatrix", M);
    glDrawArrays(GL_TRIANGLES, 0, sphere->count());

    sphere->unbind();
}
