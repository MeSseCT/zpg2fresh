#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <GL/glew.h>
#include "Observer.h"

class Camera;
class Light;

class ShaderProgram : public Observer {
public:
    ShaderProgram();
    explicit ShaderProgram(GLuint pid);
    bool loadFromFiles(const char* vertexPath, const char* fragmentPath);
    ~ShaderProgram();

    // move-only - prevent accidental double-deletes
    ShaderProgram(ShaderProgram&&) noexcept;
    ShaderProgram& operator=(ShaderProgram&&) noexcept;
    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;


    GLuint id() const { return programId_; }
    void use() const;

    // uniform helpers
    GLint uniformLocation(const std::string& name) const;
    void send(const std::string& name, const glm::mat4& m) const;
    void send(const std::string& name, const glm::vec4& v) const;
    void send(const std::string& name, const glm::vec3& v) const;
    void send(const std::string& name, const glm::vec2& v) const;
    void send(const std::string& name, float f) const;
    void send(const std::string& name, int i) const;

    // arrays of vec3 (uniform "<name>[0]")
    void sendArray3(const std::string& name, const glm::vec3* data, int count) const;

    void fetchCommonUniforms();

    // scene bindings
    void setCamera(Camera* cam);
    void attachLight(Light* L);
    void detachLight(Light* L);

    void notify() override;     
    void updateAllLights();

private:
    GLuint programId_ = 0; // must stay private
    Camera* camera_ = nullptr;
    std::vector<Light*> lights_;

    // cached locations
    GLint locView_ = -1, locProj_ = -1, locViewPos_ = -1;

    // legacy defaults - old shaders
    glm::vec3 defaultDiffuse_{1.0f, 1.0f, 1.0f};
    glm::vec3 defaultSpecular_{1.0f, 1.0f, 1.0f};
    float attConstant_ = 1.0f, attLinear_ = 0.09f, attQuadratic_ = 0.032f;
};
