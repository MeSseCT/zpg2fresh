#include "Controller.h"
#include "Camera.h"
#include <GLFW/glfw3.h>
#include <algorithm>

void Controller::onMouseButton(int button, int action, double x, double y) {
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            rmbDown_ = true;
            lastX_ = x;
            lastY_ = y;
        } else if (action == GLFW_RELEASE) {
            rmbDown_ = false;
        }
    }
}

void Controller::update(GLFWwindow* win, Camera& cam, float dt) {
    const float speed = 3.0f; // m/s
    if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS) cam.moveForward(speed * dt);
    if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS) cam.moveForward(-speed * dt);
    if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS) cam.moveLeft(-speed * dt);
    if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS) cam.moveRight(speed * dt);
    if (glfwGetKey(win, GLFW_KEY_Q) == GLFW_PRESS) cam.moveUp(-speed * dt);
    if (glfwGetKey(win, GLFW_KEY_E) == GLFW_PRESS) cam.moveUp(speed * dt);

    if (rmbDown_) {
        double x, y; glfwGetCursorPos(win, &x, &y);
        double dx = x - lastX_;
        double dy = y - lastY_;
        lastX_ = x; lastY_ = y;

        const float mouseSens = 2.0f; 
        cam.addYawPitch(static_cast<float>(dx) * mouseSens,
                        static_cast<float>(-dy) * mouseSens);
    }
}
