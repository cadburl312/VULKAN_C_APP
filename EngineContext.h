#pragma once

#pragma once

#include "BasicRender.h"
#include <GLFW/glfw3.h>

struct EngineContext {
    BasicRender& renderer;
    GLFWwindow* window;
};