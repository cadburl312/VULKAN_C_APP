#pragma once
#include <glm/glm.hpp>
#include <vulkan/vulkan_core.h>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 latlon;
    // TODO add uv for texture wrapping
};

static VkVertexInputBindingDescription getBindingDescription() {
    VkVertexInputBindingDescription bindingDescription{};

    return bindingDescription;
}


struct  VertexMap {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices; // indeces map to improve efficiency
};