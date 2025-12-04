#include "DrawableObject.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "Transform.h"
#include <GL/glew.h>
#include <glm/gtc/type_ptr.hpp>

DrawableObject::DrawableObject(Model* m, ShaderProgram* s)
    : model_(m), shader_(s) {}

DrawableObject::~DrawableObject() {
    for (auto* t : Ts_) delete t;
    Ts_.clear();
}

void DrawableObject::addTransform(Transform* t) { Ts_.push_back(t); }
void DrawableObject::setColor(const glm::vec3& rgb) { color_ = rgb; }
void DrawableObject::setColorMode(ColorMode m) { mode_ = m; }
void DrawableObject::setTexture(GLuint textureId, int textureUnit) {
    textureId_ = textureId;
    textureUnit_ = textureUnit;
    textured_ = textureId != 0;
}
void DrawableObject::clearTexture() {
    textured_ = false;
    textureId_ = 0;
}

glm::mat4 DrawableObject::composedMatrix() const {
    glm::mat4 M(1.0f);
    for (auto* t : Ts_) if (t) M = M * t->matrix();
    return M;
}

void DrawableObject::draw(const glm::mat4& V, const glm::mat4& P) {
    if (!model_ || !shader_) return;

    glm::mat4 M(1.0f);
    for (auto* t : Ts_) M = M * t->matrix();

    shader_->use();
    shader_->send("modelMatrix",      M);
    shader_->send("viewMatrix",       V);
    shader_->send("projectionMatrix", P);

    shader_->send("objectColor", color_);
    // per-object material coefficients (struct used by blinn_ml.frag)
    shader_->send("material.ra", material_.ra);
    shader_->send("material.rd", material_.rd);
    shader_->send("material.rs", material_.rs);
    shader_->send("material.h",  material_.h);
    // legacy/fallback names (some shaders may still expect flat uniforms)
    shader_->send("mat_ra", material_.ra);
    shader_->send("mat_rd", material_.rd);
    shader_->send("mat_rs", material_.rs);
    shader_->send("mat_h",  material_.h);

    int uFromNormal = (mode_ == ColorMode::NormalToColor) ? 1 : 0;
    shader_->send("uColorFromNormal", uFromNormal);

    if (mode_ == ColorMode::ConstAttribColor) {
        glVertexAttrib3f(1, color_.r, color_.g, color_.b); // attrib1 constant -for basic.vert 
    }

    if (textured_ && textureId_ != 0) {
        glActiveTexture(GL_TEXTURE0 + textureUnit_);
        glBindTexture(GL_TEXTURE_2D, textureId_);
        shader_->send("useTexture", 1);
        shader_->send("textureUnitID", textureUnit_);
        shader_->send("uvScale", uvScale_);
    } else {
        shader_->send("useTexture", 0);
    }

    model_->bind();
    glDrawArrays(GL_TRIANGLES, 0, model_->count());
    model_->unbind();

    
}
