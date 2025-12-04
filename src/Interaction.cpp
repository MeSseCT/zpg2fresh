#include "Interaction.h"

#include <GLFW/glfw3.h>
#include "Scene.h"
#include "Camera.h"
#include "DrawableObject.h"
#include "Translation.h"
#include "MatrixTransform.h"
#include "Material.h"

#include <cstdio>
#include <cmath>

SceneInteractor::~SceneInteractor() {
    delete prototype_;
    prototype_ = nullptr;
}

void SceneInteractor::windowToFramebuffer(double wx, double wy, int& px, int& py, int& fbw, int& fbh) const {
    fbw = 0; fbh = 0; int ww = 0, wh = 0;
    glfwGetFramebufferSize(window_, &fbw, &fbh);
    glfwGetWindowSize(window_, &ww, &wh);
    const double sx = (ww > 0) ? static_cast<double>(fbw) / static_cast<double>(ww) : 1.0;
    const double sy = (wh > 0) ? static_cast<double>(fbh) / static_cast<double>(wh) : 1.0;
    px = static_cast<int>(std::llround(wx * sx));
    py = static_cast<int>(std::llround(wy * sy));
}

glm::vec3 SceneInteractor::unprojectAtDepth(int px, int py, float depth, Camera* cam, int fbw, int fbh) const {
    const int ry = (fbh > 0) ? (fbh - 1 - py) : 0;
    const glm::vec4 viewport(0.0f, 0.0f, static_cast<float>(fbw), static_cast<float>(fbh));
    const glm::vec3 screenX(static_cast<float>(px), static_cast<float>(ry), depth);
    return glm::unProject(screenX, cam->viewMatrix(), cam->projectionMatrix(), viewport);
}

glm::vec3 SceneInteractor::rayPlaneIntersection(const glm::vec3& ro, const glm::vec3& rd, float planeY) const {
    // plane: y = planeY, normal (0,1,0)
    const float denom = rd.y;
    if (std::fabs(denom) < 1e-5f) return ro; // parallel; fallback to origin
    const float t = (planeY - ro.y) / denom;
    return ro + rd * t;
}

DrawableObject* SceneInteractor::clonePrototype(const DrawableObject* proto) const {
    if (!proto) return nullptr;
    auto* m = proto->model();
    auto* s = proto->shader();
    if (!m || !s) return nullptr;
    auto* n = new DrawableObject(m, s);
    n->setColorMode(proto->colorMode());
    n->setColor(proto->color());
    n->setMaterial(proto->material());
    n->setUVScale(proto->uvScale());
    if (proto->textured() && proto->textureId() != 0) {
        n->setTexture(proto->textureId(), proto->textureUnit());
    }
    return n;
}

void SceneInteractor::onMouseButton(int button, int action, int mods,
                                    double x, double y, Scene* scene, Camera* camera) {
    if (!window_ || !scene || !camera) return;
    if (action != GLFW_PRESS || button != GLFW_MOUSE_BUTTON_LEFT) return;

    int px, py, fbw, fbh; windowToFramebuffer(x, y, px, py, fbw, fbh);
    const int ry = (fbh > 0) ? (fbh - 1 - py) : 0;

    GLubyte color[4] = {0,0,0,0};
    GLfloat depth = 1.0f; GLuint index = 0;

    glReadBuffer(GL_FRONT);
    glReadPixels(px, ry, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
    glReadPixels(px, ry, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    glReadPixels(px, ry, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

    std::printf("Clicked pixel %d,%d col=%02hhx%02hhx%02hhx%02hhx depth=%f stencil=%u\n",
                px, py, color[0], color[1], color[2], color[3], depth, index);

    // alt+click- delete it 
    if ((mods & GLFW_MOD_ALT) && index > 0) {
        const size_t i = static_cast<size_t>(index - 1);
        if (scene->removeObjectByIndex(i)) {
            std::printf("Deleted object idx=%zu.\n", i);
            selected_ = nullptr;
        }
        return;
    }

    // click on object - select it and create placement template 
    if (index > 0) {
        const size_t i = static_cast<size_t>(index - 1);
        selected_ = scene->objectAt(i);
        if (selected_) {
            std::printf("Selected object idx=%zu (will place copies on next clicks).\n", i);
            delete prototype_;
            prototype_ = clonePrototype(selected_);
            // capture orientation+scale (strip translation)
            glm::mat4 base = selected_->composedMatrix();
            base[3] = glm::vec4(0,0,0,1);
            // stash in prototype_ via a MatrixTransform so we reuse same RS later
            if (prototype_) {
                prototype_->addTransform(new MatrixTransform(base));
            }
        }
        return;
    }

    if (prototype_) {
        // depth is at far plane, compute ray->plane(y=0) intersection
        glm::vec3 world;
        if (depth >= 0.99999f) {
            const glm::vec4 vp(0.0f, 0.0f, static_cast<float>(fbw), static_cast<float>(fbh));
            const glm::vec3 a(static_cast<float>(px), static_cast<float>(ry), 0.0f);
            const glm::vec3 b(static_cast<float>(px), static_cast<float>(ry), 1.0f);
            const glm::vec3 ro = glm::unProject(a, camera->viewMatrix(), camera->projectionMatrix(), vp);
            const glm::vec3 rf = glm::unProject(b, camera->viewMatrix(), camera->projectionMatrix(), vp);
            const glm::vec3 rd = glm::normalize(rf - ro);
            world = rayPlaneIntersection(ro, rd, 0.0f);
        } else {
            world = unprojectAtDepth(px, py, depth, camera, fbw, fbh);
        }

        DrawableObject* placed = clonePrototype(prototype_);
        if (placed) {
            glm::mat4 RS = prototype_->composedMatrix();
            RS[3] = glm::vec4(world, 1.0f);
            placed->addTransform(new MatrixTransform(RS));
            scene->addObject(placed);
            std::printf("Placed copy at [%f,%f,%f].\n", world.x, world.y, world.z);
        }
    }
}
