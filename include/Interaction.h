#pragma once

#include <glm/glm.hpp>
#include <GL/glew.h>

struct GLFWwindow;
class Scene;
class Camera;
class DrawableObject;

// handles stencil picking, unProject and object placement
class SceneInteractor {
public:
    void configure(GLFWwindow* win) { window_ = win; }

    //  mouse press- requires current scene + camera
    void onMouseButton(int button, int action, int mods,
                       double x, double y, Scene* scene, Camera* camera);

    void clearSelection() { selected_ = nullptr; }
    DrawableObject* selected() const { return selected_; }
    ~SceneInteractor();

private:
    GLFWwindow* window_ = nullptr;
    DrawableObject* selected_ = nullptr; // prototype to place
    DrawableObject* prototype_ = nullptr; // owned cloned template for placement

    // helpers
    void windowToFramebuffer(double wx, double wy, int& px, int& py, int& fbw, int& fbh) const;
    glm::vec3 unprojectAtDepth(int px, int py, float depth, Camera* cam, int fbw, int fbh) const;
    glm::vec3 rayPlaneIntersection(const glm::vec3& ro, const glm::vec3& rd, float planeY) const;
    DrawableObject* clonePrototype(const DrawableObject* proto) const;
};
