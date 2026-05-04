#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <GL/glew.h>
#include "Material.h"

class Model;
class ShaderProgram;
class Transform;

class DrawableObject {
public:
    enum class ColorMode { VertexColor=0, ConstAttribColor=1, NormalToColor=2 };

    explicit DrawableObject(Model* m=nullptr, ShaderProgram* s=nullptr);
    ~DrawableObject();
    void addTransform(Transform* t);
    void setColor(const glm::vec3& rgb);
    void setColorMode(ColorMode m);
    void setTexture(GLuint textureId, int textureUnit = 0);
    void clearTexture();
    void setUVScale(float s) { uvScale_ = s; }

    void setID(unsigned int id) { id_ = static_cast<unsigned int>(id & 0xFFu); }
    unsigned int id() const { return id_; }
    void setPickable(bool p) { pickable_ = p; }
    bool isPickable() const { return pickable_; }

    // query (for cloning/placement)
    Model* model() const { return model_; }
    ShaderProgram* shader() const { return shader_; }
    const glm::vec3& color() const { return color_; }
    ColorMode colorMode() const { return mode_; }
    bool textured() const { return textured_; }
    GLuint textureId() const { return textureId_; }
    int textureUnit() const { return textureUnit_; }
    float uvScale() const { return uvScale_; }

    glm::mat4 composedMatrix() const;

    void setMaterial(const Material& m) { material_ = m; }
    const Material& material() const { return material_; }

    void draw(const glm::mat4& V, const glm::mat4& P);

private:
    Model* model_ = nullptr;
    ShaderProgram* shader_ = nullptr;
    std::vector<Transform*> Ts_;
    glm::vec3 color_{1,1,1};
    ColorMode mode_{ColorMode::VertexColor};
    GLuint textureId_ = 0;
    int textureUnit_ = 0;
    bool textured_ = false;
    float uvScale_ = 1.0f; 
    Material material_{};  
    unsigned int id_ = 0;  
    bool pickable_ = true; 
};
