#pragma once
#include <GLFW/glfw3.h>

class Camera;

class Controller {
public:
    void update(GLFWwindow* win, Camera& cam, float dt);
    void onMouseButton(int button, int action, double x, double y);

private:
    bool   rmbDown_ = false;
    double lastX_   = 0.0;
    double lastY_   = 0.0;
};
