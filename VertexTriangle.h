#pragma once
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 position; // 3D point
    glm::vec3 normal;   // for lighting
    // glm::vec2 uv;    // optional, only if using textures
};