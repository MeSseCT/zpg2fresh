#include "ShaderProgram.h"
#include "Camera.h"
#include "Light.h"
#include "ShaderLoader.h"
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>

ShaderProgram::ShaderProgram() {}
ShaderProgram::ShaderProgram(GLuint pid) : programId_(pid) {}
ShaderProgram::~ShaderProgram() {
    if (programId_) glDeleteProgram(programId_);
}

bool ShaderProgram::loadFromFiles(const char* vertexPath, const char* fragmentPath) {
    ShaderLoader loader;
    if (!vertexPath || !fragmentPath) return false;
    if (!loader.addShaderFromFile(GL_VERTEX_SHADER, vertexPath)) return false;
    if (!loader.addShaderFromFile(GL_FRAGMENT_SHADER, fragmentPath)) return false;
    GLuint pid = loader.link();
    if (!pid) return false;

    if (programId_) glDeleteProgram(programId_);
    programId_ = pid;

    // refresh cached locations since program changed
    fetchCommonUniforms();
    return true;
}

// --- moves ---
ShaderProgram::ShaderProgram(ShaderProgram&& o) noexcept {
    programId_ = o.programId_; o.programId_ = 0;
    camera_    = o.camera_;    o.camera_    = nullptr;
    lights_    = std::move(o.lights_);
    locView_   = o.locView_;   locProj_ = o.locProj_; locViewPos_ = o.locViewPos_;
    defaultDiffuse_  = o.defaultDiffuse_;
    defaultSpecular_ = o.defaultSpecular_;
    attConstant_     = o.attConstant_;
    attLinear_       = o.attLinear_;
    attQuadratic_    = o.attQuadratic_;
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& o) noexcept {
    if (this == &o) return *this;
    if (programId_) glDeleteProgram(programId_);
    programId_ = o.programId_; o.programId_ = 0;
    camera_    = o.camera_;    o.camera_    = nullptr;
    lights_    = std::move(o.lights_);
    locView_   = o.locView_;   locProj_ = o.locProj_; locViewPos_ = o.locViewPos_;
    defaultDiffuse_  = o.defaultDiffuse_;
    defaultSpecular_ = o.defaultSpecular_;
    attConstant_     = o.attConstant_;
    attLinear_       = o.attLinear_;
    attQuadratic_    = o.attQuadratic_;
    return *this;
}

// --- use/bind ---
void ShaderProgram::use() const {
    if (programId_) glUseProgram(programId_);
}

// --- uniforms ---
GLint ShaderProgram::uniformLocation(const std::string& name) const {
    if (!programId_) return -1;
    return glGetUniformLocation(programId_, name.c_str());
}

void ShaderProgram::send(const std::string& name, const glm::mat4& m) const {
    if (GLint loc = uniformLocation(name); loc != -1)
        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(m));
}
void ShaderProgram::send(const std::string& name, const glm::vec4& v) const {
    if (GLint loc = uniformLocation(name); loc != -1)
        glUniform4fv(loc, 1, glm::value_ptr(v));
}
void ShaderProgram::send(const std::string& name, const glm::vec3& v) const {
    if (GLint loc = uniformLocation(name); loc != -1)
        glUniform3fv(loc, 1, glm::value_ptr(v));
}
void ShaderProgram::send(const std::string& name, const glm::vec2& v) const {
    if (GLint loc = uniformLocation(name); loc != -1)
        glUniform2fv(loc, 1, glm::value_ptr(v));
}
void ShaderProgram::send(const std::string& name, float f) const {
    if (GLint loc = uniformLocation(name); loc != -1)
        glUniform1f(loc, f);
}
void ShaderProgram::send(const std::string& name, int i) const {
    if (GLint loc = uniformLocation(name); loc != -1)
        glUniform1i(loc, i);
}

void ShaderProgram::sendArray3(const std::string& name, const glm::vec3* data, int count) const {
    if (!programId_ || !data || count <= 0) return;
    if (GLint loc = uniformLocation(name + "[0]"); loc != -1)
        glUniform3fv(loc, count, glm::value_ptr(data[0]));
}

void ShaderProgram::fetchCommonUniforms() {
    locView_    = uniformLocation("viewMatrix");
    locProj_    = uniformLocation("projectionMatrix");
    locViewPos_ = uniformLocation("viewPosition");
}

// --- scene bindings ---
void ShaderProgram::setCamera(Camera* cam) { camera_ = cam; }

void ShaderProgram::attachLight(Light* L) {
    if (!L) return;
    if (std::find(lights_.begin(), lights_.end(), L) == lights_.end())
        lights_.push_back(L);
}
void ShaderProgram::detachLight(Light* L) {
    lights_.erase(std::remove(lights_.begin(), lights_.end(), L), lights_.end());
}

void ShaderProgram::updateAllLights() {
    const int n = static_cast<int>(lights_.size());
    send("numberOfLights", n);
    for (int i = 0; i < n; ++i) {
        Light* L = lights_[i];
        send("lights[" + std::to_string(i) + "].position", L ? glm::vec3(L->position()) : glm::vec3(0.0f));
        send("lights[" + std::to_string(i) + "].diffuse",  defaultDiffuse_);
        send("lights[" + std::to_string(i) + "].specular", defaultSpecular_);
        send("lights[" + std::to_string(i) + "].constant", attConstant_);
        send("lights[" + std::to_string(i) + "].linear",   attLinear_);
        send("lights[" + std::to_string(i) + "].quadratic",attQuadratic_);
    }
}

void ShaderProgram::notify() {
    use();
    // use cached locations to avoid extra lookups
    if (camera_) {
        if (locView_    != -1) glUniformMatrix4fv(locView_,    1, GL_FALSE, glm::value_ptr(camera_->viewMatrix()));
        if (locProj_    != -1) glUniformMatrix4fv(locProj_,    1, GL_FALSE, glm::value_ptr(camera_->projectionMatrix()));
        if (locViewPos_ != -1) glUniform3fv     (locViewPos_,  1, glm::value_ptr(camera_->position()));
    }
    updateAllLights();
}
