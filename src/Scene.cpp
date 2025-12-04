#include "Scene.h"
#include "DrawableObject.h"
#include "Camera.h"
#include <GL/glew.h>
#include <algorithm>

Scene::Scene() {
    camera_.setPosition(glm::vec3(0.0f, 0.0f, 3.0f));
    camera_.lookAt(glm::vec3(0.0f, 0.0f, 0.0f));
    camera_.setFov(60.0f);
}

Scene::~Scene() {
    for (auto* o : objects_) delete o;
    objects_.clear();
}

void Scene::addObject(DrawableObject* object) {
    objects_.push_back(object);
}
// main scene; derived scenes may override specifics but still call this render
void Scene::render() {
    const glm::mat4 V = camera_.viewMatrix();
    const glm::mat4 P = camera_.projectionMatrix();

    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glStencilMask(0xFF);

    // using vector index+1 as stencil id for stable mapping. non-pickable -- id 0.
    for (size_t i = 0; i < objects_.size(); ++i) {
        auto* o = objects_[i];
        if (!o) continue;
        unsigned int sid = o->isPickable() ? static_cast<unsigned int>(i + 1) : 0u;
        o->setID(sid);
        glStencilFunc(GL_ALWAYS, static_cast<GLint>(sid), 0xFF);
        o->draw(V, P);
    }

    glDisable(GL_STENCIL_TEST);
}

Camera* Scene::getCamera() {
    return &camera_;
}

bool Scene::removeObjectByIndex(size_t i) {
    if (i >= objects_.size()) return false;
    auto* obj = objects_[i];
    objects_.erase(objects_.begin() + static_cast<long>(i));
    delete obj;
    return true;
}

bool Scene::removeObject(DrawableObject* obj) {
    auto it = std::find(objects_.begin(), objects_.end(), obj);
    if (it == objects_.end()) return false;
    delete *it;
    objects_.erase(it);
    return true;
}
