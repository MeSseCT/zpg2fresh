#pragma once
#include <GL/glew.h>
#include <string>
#include <vector>

class ShaderLoader final {
public:
    ShaderLoader() = default;
    ~ShaderLoader();

    ShaderLoader(const ShaderLoader&) = delete;
    ShaderLoader& operator=(const ShaderLoader&) = delete;
    ShaderLoader(ShaderLoader&& other) noexcept;
    ShaderLoader& operator=(ShaderLoader&& other) noexcept;

    bool addShaderFromFile(GLenum type, const std::string& path);
    bool addShaderFromSource(GLenum type, const std::string& source);

    GLuint link();
    void reset();

private:
    std::vector<GLuint> shaders_{};

    static bool checkCompile(GLuint sid, const char* label);
    static bool checkLink(GLuint pid);
    static std::string readTextFile(const std::string& path);
};
