#include "Application.h"

#include "RenderUtils.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Camera.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

void Application::setPhongCommon(ShaderProgram* prog, Camera* cam,
                                 const glm::vec3& lightPos,
                                 const glm::vec3& ambient) {
    if (!prog || !cam) return;
    const glm::mat4 V = cam->viewMatrix();
    const glm::mat4 P = cam->projectionMatrix();
    prog->use();
    prog->send("viewMatrix", V);
    prog->send("projectionMatrix", P);
    prog->send("viewPosition", cam->position());
    prog->send("lightPosition", lightPos);
    prog->send("ambientColor", ambient);
    prog->send("useTexture", 0);
}

void Application::renderScene2Phong(Camera* cam) {
    if (!lightPhong_ || !sphereModel_ || !cam) return;
    setPhongCommon(lightPhong_, cam, light_.position(), glm::vec3(0.25f));

    const float wTest = 500.0f;
    glm::mat4 customTransform(1.0f);
    customTransform[3][3] = 20.0f; // m44 = 20
    lightPhong_->send("useHomTest", 1);
    lightPhong_->send("w", wTest);
    lightPhong_->send("customTransform", customTransform);

    sphereModel_->bind();
    const float d = 0.60f, s = 0.35f;
    const glm::vec3 col(0.85f, 0.90f, 1.0f);
    glm::vec3 pos[4] = {{+d,0,0},{-d,0,0},{0,+d,0},{0,-d,0}};
    for (auto& p : pos) {
        glm::mat4 M(1.0f);
        M = glm::translate(M, p);
        M = glm::scale(M, glm::vec3(s));
        lightPhong_->send("modelMatrix", M);
        lightPhong_->send("objectColor", col);
        glDrawArrays(GL_TRIANGLES, 0, sphereModel_->count());
    }
    sphereModel_->unbind();

    lightPhong_->send("useHomTest", 0);
}




void Application::renderSkybox(Camera* cam) {
    if (!skyboxProg_ || !skyboxModel_ || !skyboxTex_ || !cam) return;

    glm::mat4 V = cam->viewMatrix();
    glm::mat4 P = cam->projectionMatrix();

    glDepthMask(GL_FALSE); 
    skyboxProg_->use();
    skyboxProg_->send("viewMatrix", V);
    skyboxProg_->send("projectionMatrix", P);
    // night tint - cubemap 
    skyboxProg_->send("skyTint", glm::vec3(0.08f, 0.08f, 0.12f));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTex_);
    skyboxProg_->send("skybox", 0);

    skyboxModel_->bind();
    glDrawArrays(GL_TRIANGLES, 0, skyboxModel_->count());
    skyboxModel_->unbind();

    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    glDepthMask(GL_TRUE);
}
