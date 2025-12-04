#pragma once
#include <GL/glew.h>
#include <cstddef>

enum class ModelType {
    PosColor6,
    PosNorm6,
    PosNormTex8   // obj (pos+norm+uv)
};

class Model {
public:
    Model() = default;
    ~Model();

    Model(Model&&) noexcept;
    Model& operator=(Model&&) noexcept;

    static Model createPosColor6(const float* data, size_t bytes);
    static Model createPosNorm6 (const float* data, size_t bytes);
    static Model createPosNormTex8(const float* data, size_t bytes);


    // load obj
    static Model fromOBJ(const char* name,
                         const char* assetsSubdir = "assets/",
                         bool triangulate = true);

    void bind() const;
    void unbind() const;

    GLsizei count() const { return vertexCount; }
    ModelType getType() const { return type; }

private:
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLsizei vertexCount = 0;
    ModelType type = ModelType::PosColor6;

    friend class DrawableObject; // 
};
