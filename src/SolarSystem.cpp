#include "SolarSystem.h"

#include "Model.h"
#include "ShaderProgram.h"
#include "Light.h"
#include "Camera.h"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

void SolarSystemController::initialize(const SolarSystemConfig& cfg) {
    cfg_ = cfg;
    initialized_ = true;

    sun_ = {};
    sun_.name        = "Sun";
    sun_.radius      = 1.0f;
    sun_.orbitRadius = 0.0f;
    sun_.spinSpeed   = glm::radians(5.0f);
    sun_.orbitSpeed  = 0.0f;
    sun_.color       = glm::vec3(1.0f, 0.95f, 0.6f);
    sun_.textureId   = cfg_.sunTex;
    sun_.parent      = nullptr;
    sun_.emissive    = 1.5f;

    mercury_ = {};
    mercury_.name        = "Mercury";
    mercury_.radius      = 0.12f;
    mercury_.orbitRadius = 3.6f;
    mercury_.spinSpeed   = glm::radians(2.0f);
    mercury_.orbitSpeed  = glm::radians(75.0f);
    mercury_.color       = glm::vec3(0.8f, 0.7f, 0.6f);
    mercury_.textureId   = cfg_.mercuryTex;
    mercury_.parent      = &sun_;

    venus_ = {};
    venus_.name        = "Venus";
    venus_.radius      = 0.28f;
    venus_.orbitRadius = 5.1f;
    venus_.spinSpeed   = glm::radians(0.5f);
    venus_.orbitSpeed  = glm::radians(46.0f);
    venus_.color       = glm::vec3(0.95f, 0.85f, 0.55f);
    venus_.textureId   = cfg_.venusTex;
    venus_.parent      = &sun_;

    earth_ = {};
    earth_.name        = "Earth";
    earth_.radius      = 0.30f;
    earth_.orbitRadius = 6.9f;
    earth_.spinSpeed   = glm::radians(90.0f);
    earth_.orbitSpeed  = glm::radians(36.0f);
    earth_.color       = glm::vec3(0.20f, 0.55f, 0.95f);
    earth_.textureId   = cfg_.earthTex;
    earth_.parent      = &sun_;

    moon_ = {};
    moon_.name        = "Moon";
    moon_.radius      = 0.10f;
    moon_.orbitRadius = 0.55f;
    moon_.spinSpeed   = glm::radians(10.0f);
    moon_.orbitSpeed  = glm::radians(140.0f);
    moon_.color       = glm::vec3(0.8f, 0.8f, 0.85f);
    moon_.textureId   = cfg_.moonTex;
    moon_.parent      = &earth_;

    login_ = {};
    login_.name     = "Login";
    login_.radius      = 0.20f;
    login_.orbitRadius = 1.40f;
    login_.spinSpeed   = glm::radians(10.0f);
    login_.orbitSpeed  = glm::radians(200.0f);
    login_.color       = glm::vec3(0.8f, 0.8f, 0.85f);
    login_.parent      = &earth_;
    login_.mesh        = cfg_.loginModel ? cfg_.loginModel : cfg_.planetModel;

    mars_ = {};
    mars_.name        = "Mars";
    mars_.radius      = 0.16f;
    mars_.orbitRadius = 9.0f;
    mars_.spinSpeed   = glm::radians(80.0f);
    mars_.orbitSpeed  = glm::radians(24.0f);
    mars_.color       = glm::vec3(0.95f, 0.45f, 0.30f);
    mars_.textureId   = cfg_.marsTex;
    mars_.parent      = &sun_;

    phobos_ = {};
    phobos_.name        = "Phobos";
    phobos_.radius      = 0.06f;
    phobos_.orbitRadius = 0.42f;
    phobos_.spinSpeed   = glm::radians(30.0f);
    phobos_.orbitSpeed  = glm::radians(180.0f);
    phobos_.color       = glm::vec3(0.75f, 0.75f, 0.78f);
    phobos_.textureId   = cfg_.moonTex;
    phobos_.parent      = &mars_;

    deimos_ = {};
    deimos_.name        = "Deimos";
    deimos_.radius      = 0.045f;
    deimos_.orbitRadius = 0.60f;
    deimos_.spinSpeed   = glm::radians(25.0f);
    deimos_.orbitSpeed  = glm::radians(140.0f);
    deimos_.color       = glm::vec3(0.78f, 0.78f, 0.80f);
    deimos_.textureId   = cfg_.moonTex;
    deimos_.parent      = &mars_;

    jupiter_ = {};
    jupiter_.name        = "Jupiter";
    jupiter_.radius      = 0.90f;
    jupiter_.orbitRadius = 14.4f;
    jupiter_.spinSpeed   = glm::radians(200.0f);
    jupiter_.orbitSpeed  = glm::radians(9.0f);
    jupiter_.color       = glm::vec3(0.88f, 0.76f, 0.62f);
    jupiter_.textureId   = cfg_.jupiterTex;
    jupiter_.parent      = &sun_;

    io_ = {};
    io_.name        = "Io";
    io_.radius      = 0.09f;
    io_.orbitRadius = 1.4f;
    io_.spinSpeed   = glm::radians(25.0f);
    io_.orbitSpeed  = glm::radians(160.0f);
    io_.color       = glm::vec3(0.85f, 0.80f, 0.72f);
    io_.textureId   = cfg_.moonTex;
    io_.parent      = &jupiter_;

    europa_ = {};
    europa_.name        = "Europa";
    europa_.radius      = 0.085f;
    europa_.orbitRadius = 1.6f;
    europa_.spinSpeed   = glm::radians(22.0f);
    europa_.orbitSpeed  = glm::radians(150.0f);
    europa_.color       = glm::vec3(0.82f, 0.83f, 0.86f);
    europa_.textureId   = cfg_.moonTex;
    europa_.parent      = &jupiter_;

    ganymede_ = {};
    ganymede_.name        = "Ganymede";
    ganymede_.radius      = 0.11f;
    ganymede_.orbitRadius = 1.8f;
    ganymede_.spinSpeed   = glm::radians(20.0f);
    ganymede_.orbitSpeed  = glm::radians(140.0f);
    ganymede_.color       = glm::vec3(0.80f, 0.82f, 0.85f);
    ganymede_.textureId   = cfg_.moonTex;
    ganymede_.parent      = &jupiter_;

    callisto_ = {};
    callisto_.name        = "Callisto";
    callisto_.radius      = 0.10f;
    callisto_.orbitRadius = 2.0f;
    callisto_.spinSpeed   = glm::radians(18.0f);
    callisto_.orbitSpeed  = glm::radians(130.0f);
    callisto_.color       = glm::vec3(0.78f, 0.80f, 0.83f);
    callisto_.textureId   = cfg_.moonTex;
    callisto_.parent      = &jupiter_;

    amalthea_ = {};
    amalthea_.name        = "Amalthea";
    amalthea_.radius      = 0.06f;
    amalthea_.orbitRadius = 2.2f;
    amalthea_.spinSpeed   = glm::radians(28.0f);
    amalthea_.orbitSpeed  = glm::radians(170.0f);
    amalthea_.color       = glm::vec3(0.82f, 0.78f, 0.74f);
    amalthea_.textureId   = cfg_.moonTex;
    amalthea_.parent      = &jupiter_;

    saturn_ = {};
    saturn_.name        = "Saturn";
    saturn_.radius      = 0.80f;
    saturn_.orbitRadius = 19.2f;
    saturn_.spinSpeed   = glm::radians(180.0f);
    saturn_.orbitSpeed  = glm::radians(6.0f);
    saturn_.color       = glm::vec3(0.95f, 0.88f, 0.70f);
    saturn_.textureId   = cfg_.saturnTex;
    saturn_.parent      = &sun_;

    uranus_ = {};
    uranus_.name        = "Uranus";
    uranus_.radius      = 0.60f;
    uranus_.orbitRadius = 24.9f;
    uranus_.spinSpeed   = glm::radians(140.0f);
    uranus_.orbitSpeed  = glm::radians(4.0f);
    uranus_.color       = glm::vec3(0.70f, 0.88f, 0.92f);
    uranus_.textureId   = cfg_.uranusTex;
    uranus_.parent      = &sun_;

    neptune_ = {};
    neptune_.name        = "Neptune";
    neptune_.radius      = 0.55f;
    neptune_.orbitRadius = 30.0f;
    neptune_.spinSpeed   = glm::radians(150.0f);
    neptune_.orbitSpeed  = glm::radians(3.0f);
    neptune_.color       = glm::vec3(0.38f, 0.55f, 0.95f);
    neptune_.textureId   = cfg_.neptuneTex;
    neptune_.parent      = &sun_;

    sun_.spinAngle = sun_.orbitAngle = 0.0f;
    mercury_.spinAngle = mercury_.orbitAngle = 0.0f;
    venus_.spinAngle = venus_.orbitAngle = 0.0f;
    earth_.spinAngle = earth_.orbitAngle = 0.0f;
    moon_.spinAngle = moon_.orbitAngle = 0.0f;
    mars_.spinAngle = mars_.orbitAngle = 0.0f;
    phobos_.spinAngle = phobos_.orbitAngle = 0.0f;
    deimos_.spinAngle = deimos_.orbitAngle = 0.0f;
    jupiter_.spinAngle = jupiter_.orbitAngle = 0.0f;
    io_.spinAngle      = io_.orbitAngle      = 0.0f;
    europa_.spinAngle  = europa_.orbitAngle  = 0.0f;
    ganymede_.spinAngle= ganymede_.orbitAngle= 0.0f;
    callisto_.spinAngle= callisto_.orbitAngle=0.0f;
    amalthea_.spinAngle= amalthea_.orbitAngle=0.0f;
    saturn_.spinAngle  = saturn_.orbitAngle  = 0.0f;
    uranus_.spinAngle  = uranus_.orbitAngle  = 0.0f;
    neptune_.spinAngle = neptune_.orbitAngle = 0.0f;
    login_.spinAngle = login_.orbitAngle = 0.0f;

    update(0.0f);
}

void SolarSystemController::advancePlanets(float dt) {
    auto advance = [dt](Planet& p) {
        p.orbitAngle += p.orbitSpeed * dt;
        p.spinAngle  += p.spinSpeed * dt;
    };

    advance(sun_);
    advance(mercury_);
    advance(venus_);
    advance(earth_);
    advance(moon_);
    advance(login_);
    advance(mars_);
    advance(phobos_);
    advance(deimos_);
    advance(jupiter_);
    advance(io_);
    advance(europa_);
    advance(ganymede_);
    advance(callisto_);
    advance(amalthea_);
    advance(saturn_);
    advance(uranus_);
    advance(neptune_);
}

void SolarSystemController::computeMatrices() {
    auto computeMatrix = [](Planet& p) {
        glm::vec3 parentPos(0.0f);
        if (p.parent) {
            parentPos = glm::vec3(p.parent->modelMatrix[3]);
        }

        glm::vec3 orbitPos(0.0f);
        if (p.orbitRadius != 0.0f) {
            float c = std::cos(p.orbitAngle);
            float s = std::sin(p.orbitAngle);
            orbitPos = glm::vec3(c * p.orbitRadius, 0.0f, s * p.orbitRadius);
            

            
        }
     

        glm::vec3 worldPos = parentPos + orbitPos;

        glm::mat4 M(1.0f);
        M = glm::translate(M, worldPos);
        M = glm::rotate(M, p.spinAngle, glm::vec3(0, 1, 0));
        M = glm::scale(M, glm::vec3(p.radius));
        p.modelMatrix = M;
    };

    computeMatrix(sun_);
    computeMatrix(mercury_);
    computeMatrix(venus_);
    computeMatrix(earth_);
    computeMatrix(moon_);
    computeMatrix(login_);
    computeMatrix(mars_);
    computeMatrix(phobos_);
    computeMatrix(deimos_);
    computeMatrix(jupiter_);
    computeMatrix(io_);
    computeMatrix(europa_);
    computeMatrix(ganymede_);
    computeMatrix(callisto_);
    computeMatrix(amalthea_);
    computeMatrix(saturn_);
    computeMatrix(uranus_);
    computeMatrix(neptune_);

}

void SolarSystemController::update(float dt) {
    if (!initialized_) return;
    advancePlanets(dt);
    computeMatrices();
}

void SolarSystemController::setPhongCommon() {
    if (!cfg_.shader || !cfg_.camera || !cfg_.light) return;
    const glm::mat4 V = cfg_.camera->viewMatrix();
    const glm::mat4 P = cfg_.camera->projectionMatrix();
    cfg_.shader->use();
    cfg_.shader->send("viewMatrix", V);
    cfg_.shader->send("projectionMatrix", P);
    cfg_.shader->send("viewPosition", cfg_.camera->position());
    cfg_.shader->send("lightPosition", cfg_.light->position());
    cfg_.shader->send("ambientColor", glm::vec3(0.20f));
    cfg_.shader->send("useTexture", 0);
}

void SolarSystemController::drawBody(const Planet& p) {
    Model* model = p.mesh ? p.mesh : cfg_.planetModel;
    if (!cfg_.shader || !model) return;

    cfg_.shader->use();
    cfg_.shader->send("modelMatrix", p.modelMatrix);

    const bool hasValidTex = (p.textureId != 0 && glIsTexture(p.textureId));
    glm::vec3 baseColor = hasValidTex ? glm::vec3(1.0f) : p.color;
    cfg_.shader->send("objectColor", baseColor);
    cfg_.shader->send("uEmissive", p.emissive);

    if (hasValidTex) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, p.textureId);
        cfg_.shader->send("textureUnitID", 0);
        cfg_.shader->send("useTexture", 1);
    } else {
        cfg_.shader->send("useTexture", 0);
    }

    model->bind();
    glDrawArrays(GL_TRIANGLES, 0, model->count());
    model->unbind();

    if (hasValidTex) {
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}

void SolarSystemController::render() {
    if (!initialized_) return;
    if (!cfg_.shader || !cfg_.planetModel || !cfg_.camera || !cfg_.light) return;

    glm::vec3 sunPos = glm::vec3(sun_.modelMatrix[3]);
    cfg_.light->setPosition(sunPos);

    setPhongCommon();

    drawBody(sun_);
    drawBody(mercury_);
    drawBody(venus_);
    drawBody(earth_);
    drawBody(moon_);
    drawBody(login_);
    drawBody(mars_);
    drawBody(phobos_);
    drawBody(deimos_);
    drawBody(jupiter_);
    drawBody(io_);
    drawBody(europa_);
    drawBody(ganymede_);
    drawBody(callisto_);
    drawBody(amalthea_);
    drawBody(saturn_);
    drawBody(uranus_);
    drawBody(neptune_);
}
