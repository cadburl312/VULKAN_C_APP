#pragma once

#pragma once

#include "BasicRender.h"
#include "UIRender.h"
#include <GLFW/glfw3.h>

struct EngineContext {
    BasicRender& renderer;
    UIRender& uiRenderer;
    GLFWwindow* window;
};