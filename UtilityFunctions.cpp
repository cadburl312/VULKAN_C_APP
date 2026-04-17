#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <optional>
#include <set>
#include <cstdint> // Necessary for uint32_t
#include <limits> // Necessary for std::numeric_limits
#include <algorithm> // Necessary for std::clamp
#include "UtilityFunctions.h"
#include <cmath>
QueueFamilyIndices Utilityfunctions::findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    GraphicsQueues queues{};
    QueueFamilyIndices indices;

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

    int i = 0;
    for (const auto& queueFamily : queueFamilies) {
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            queues.graphicsQue.graphicsFamily = i;
            indices.graphicsFamily = i;
        }

        VkBool32 presentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);

        if (presentSupport) {
            indices.presentFamily = i;
        }

        if (indices.isComplete()) {
            break;
        }

        i++;
    }

    return indices;
}

GraphicsQueues Utilityfunctions::findAllQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface) {
    GraphicsQueues queues{};

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());
    int i = 0;
    bool hasGraphicsQue = false;
    bool hasTransferQue = false;
    for (const auto& queueFamily : queueFamilies) {
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT && !hasGraphicsQue) {
            queues.graphicsQue.graphicsFamily = i;
            VkBool32 presentSupport = false;
            vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
            hasGraphicsQue = (bool) presentSupport;
            if (presentSupport) {
                queues.graphicsQue.presentFamily = i;
            }
        }

        if (!(queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) && (queueFamily.queueFlags & VK_QUEUE_TRANSFER_BIT) && !hasTransferQue) {
            queues.parallelTransferQue = QueueFamilyIndices{};
            queues.parallelTransferQue->graphicsFamily = i;
            hasTransferQue = true;
        }

        if (hasGraphicsQue && hasTransferQue) {
            break;
        }
        i++;
    }
    return queues;
    //TODO, IF SOMEHOW HAS TO GRAPHICS QUE, THROW NO COMPATABLE GPU ERROR

}

void Utilityfunctions::createImage(VkPhysicalDevice physicalDevice, VkDevice device, uint32_t width, uint32_t height, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage& image, VkDeviceMemory& imageMemory, uint32_t imageCount) {
    VkImageCreateInfo imageInfo{};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.extent.width = width;
    imageInfo.extent.height = height;
    imageInfo.extent.depth = 1;
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = imageCount;
    imageInfo.format = format;
    imageInfo.tiling = tiling;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    imageInfo.usage = usage;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    


    initialiseImage(device, imageInfo, image, physicalDevice, properties, imageMemory);
}

void Utilityfunctions::initialiseImage(VkDevice device, VkImageCreateInfo& imageInfo, VkImage& image, VkPhysicalDevice physicalDevice, VkMemoryPropertyFlags properties, VkDeviceMemory& imageMemory)
{
    if (vkCreateImage(device, &imageInfo, nullptr, &image) != VK_SUCCESS) {
        throw std::runtime_error("failed to create image!");
    }

    VkMemoryRequirements memRequirements;
    vkGetImageMemoryRequirements(device, image, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = findMemoryTypeBetter(physicalDevice, memRequirements.memoryTypeBits, properties);

    if (vkAllocateMemory(device, &allocInfo, nullptr, &imageMemory) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate image memory!");
    }

    vkBindImageMemory(device, image, imageMemory, 0);
}


uint32_t Utilityfunctions::findMemoryTypeBetter(VkPhysicalDevice physicalDevice, uint32_t typeFilter, VkMemoryPropertyFlags properties)
{
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);
    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
        if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
            return i;
        }
    }
    std::cout << "i bet it is this one";
    throw std::runtime_error("failed to find suitable memory type!");
    return 0;
}

bool Utilityfunctions::raySphereIntersect(
    const glm::vec3& origin,
    const glm::vec3& direction, // must be normalized
    const glm::vec3& center,
    float radius,
    float& tHit // output: distance along ray
) {
    glm::vec3 oc = origin - center;

    float a = glm::dot(direction, direction); // = 1 if normalized
    float b = 2.0f * glm::dot(oc, direction);
    float c = glm::dot(oc, oc) - radius * radius;

    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0.0f)
        return false; // no hit

    float sqrtD = sqrt(discriminant);

    // nearest hit
    float t1 = (-b - sqrtD) / (2.0f * a);
    float t2 = (-b + sqrtD) / (2.0f * a);

    // we want the closest positive t
    if (t1 > 0.0f) {
        tHit = t1;
        return true;
    }
    if (t2 > 0.0f) {
        tHit = t2;
        return true;
    }

    return false; // both behind camera
}


