#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Camera.h"

class DrawableObject;

class Scene {
public:
    Scene();
    ~Scene();

    void addObject(DrawableObject* object);
    void render();

    Camera* getCamera();

    // object management helpers (for picking/collecting)
    size_t objectCount() const { return objects_.size(); }
    DrawableObject* objectAt(size_t i) { return (i < objects_.size()) ? objects_[i] : nullptr; }
    bool removeObjectByIndex(size_t i);
    bool removeObject(DrawableObject* obj);

private:
    std::vector<DrawableObject*> objects_;
    Camera camera_;
};
