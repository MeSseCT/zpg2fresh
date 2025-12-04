#pragma once

class Scene;
class Model;
class ShaderProgram;

namespace scene_builder {

void BuildTriangleScene(Scene& scene, Model* triangle, ShaderProgram* shader);
void BuildSphereCrossScene(Scene& scene, Model* sphere, ShaderProgram* shader);

}
