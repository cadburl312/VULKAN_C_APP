#pragma once

#include <iostream>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include "QueueFamilyIndices.h"
#include <cmath>
#include <glm/glm.hpp>

struct GraphicsQueues {
	QueueFamilyIndices graphicsQue;
	std::optional<QueueFamilyIndices> parallelTransferQue; //potentially does not exist on all hardware
	// TODO add uv for texture wrapping
};

class Utilityfunctions {

public:
	static QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface);

	static GraphicsQueues findAllQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface);

	static void createImage(VkPhysicalDevice physicalDevice, VkDevice device, uint32_t width, uint32_t height, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage& image, VkDeviceMemory& imageMemory, uint32_t imageCount );

	static void initialiseImage(VkDevice device, VkImageCreateInfo& imageInfo, VkImage& image, VkPhysicalDevice physicalDevice, VkMemoryPropertyFlags properties, VkDeviceMemory& imageMemory);

	static uint32_t findMemoryTypeBetter(VkPhysicalDevice device, uint32_t typeFilter, VkMemoryPropertyFlags properties);

	static bool raySphereIntersect(
		const glm::vec3& origin,
		const glm::vec3& direction, // must be normalized
		const glm::vec3& center,
		float radius,
		float& tHit // output: distance along ray
	);

private:


};

