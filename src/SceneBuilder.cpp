#include "SceneBuilder.h"

#include "Scene.h"
#include "DrawableObject.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Translation.h"
#include "Scale.h"

#include <glm/glm.hpp>

namespace scene_builder {

void BuildTriangleScene(Scene& scene, Model* triangle, ShaderProgram* shader) {
    if (!triangle || !shader) return;
    auto* object = new DrawableObject(triangle, shader);
    object->setColorMode(DrawableObject::ColorMode::VertexColor);
    scene.addObject(object);
}

void BuildSphereCrossScene(Scene& scene, Model* sphere, ShaderProgram* shader) {
    if (!sphere || !shader) return;
    auto addSphere = [&](const glm::vec3& pos) {
        auto* object = new DrawableObject(sphere, shader);
        object->setColorMode(DrawableObject::ColorMode::ConstAttribColor);
        object->setColor(glm::vec3(0.85f, 0.90f, 1.0f));
        object->addTransform(new Translation(pos));
        object->addTransform(new Scale(glm::vec3(0.35f)));
        scene.addObject(object);
    };

    const float d = 0.6f;
    addSphere({+d, 0.0f, 0.0f});
    addSphere({-d, 0.0f, 0.0f});
    addSphere({0.0f, +d, 0.0f});
    addSphere({0.0f, -d, 0.0f});
}

} 
