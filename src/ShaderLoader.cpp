#include "ShaderLoader.h"

#include <fstream>
#include <iostream>
#include <sstream>

ShaderLoader::~ShaderLoader() {
    reset();
}

ShaderLoader::ShaderLoader(ShaderLoader&& other) noexcept {
    shaders_ = std::move(other.shaders_);
    other.shaders_.clear();
}

ShaderLoader& ShaderLoader::operator=(ShaderLoader&& other) noexcept {
    if (this != &other) {
        reset();
        shaders_ = std::move(other.shaders_);
        other.shaders_.clear();
    }
    return *this;
}

bool ShaderLoader::addShaderFromFile(GLenum type, const std::string& path) {
    const std::string source = readTextFile(path);
    if (source.empty()) {
        std::cerr << "ShaderLoader: no source read from '" << path << "'.\n";
        return false;
    }
    return addShaderFromSource(type, source);
}

bool ShaderLoader::addShaderFromSource(GLenum type, const std::string& source) {
    if (source.empty()) {
        std::cerr << "Empty shader source supplied.\n";
        return false;
    }

    GLuint sid = glCreateShader(type);
    if (!sid) {
        std::cerr << "glCreateShader failed for type " << type << ".\n";
        return false;
    }
    const char* src = source.c_str();
    glShaderSource(sid, 1, &src, nullptr);
    glCompileShader(sid);

    const char* label =
        (type == GL_VERTEX_SHADER ? "Vertex" :
        (type == GL_FRAGMENT_SHADER ? "Fragment" : "Shader"));

    if (!checkCompile(sid, label)) {
        glDeleteShader(sid);
        return false;
    }

    shaders_.push_back(sid);
    return true;
}

GLuint ShaderLoader::link() {
    if (shaders_.empty()) return 0;

    GLuint pid = glCreateProgram();
    if (!pid) {
        std::cerr << "ShaderLoader: glCreateProgram failed.\n";
        reset();
        return 0;
    }
    for (GLuint sid : shaders_) glAttachShader(pid, sid);
    glLinkProgram(pid);

    const bool linked = checkLink(pid);

    for (GLuint sid : shaders_) {
        glDetachShader(pid, sid);
        glDeleteShader(sid);
    }
    shaders_.clear();

    if (!linked) {
        glDeleteProgram(pid);   // still need to dispose the program when link failed
        return 0;
    }
    return pid;
}

void ShaderLoader::reset() {
    for (GLuint sid : shaders_) glDeleteShader(sid);
    shaders_.clear();
}

bool ShaderLoader::checkCompile(GLuint sid, const char* label) {
    GLint status = GL_FALSE;
    glGetShaderiv(sid, GL_COMPILE_STATUS, &status);
    if (status == GL_TRUE) return true;

    GLint infoLen = 0;
    glGetShaderiv(sid, GL_INFO_LOG_LENGTH, &infoLen);
    std::string log(infoLen, '\0');
    glGetShaderInfoLog(sid, infoLen, nullptr, log.data());
    std::cerr << "Compile failure in " << label << ":\n" << log << std::endl;
    return false;
}

bool ShaderLoader::checkLink(GLuint pid) {
    GLint ok = GL_FALSE;
    glGetProgramiv(pid, GL_LINK_STATUS, &ok);
    if (ok == GL_TRUE) return true;

    GLint infoLen = 0;
    glGetProgramiv(pid, GL_INFO_LOG_LENGTH, &infoLen);
    std::string log(infoLen, '\0');
    glGetProgramInfoLog(pid, infoLen, nullptr, log.data());
    std::cerr << "Linker failure:\n" << log << std::endl;
    return false;
}

std::string ShaderLoader::readTextFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Unable to open shader file: " << path << std::endl;
        return {};
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}
