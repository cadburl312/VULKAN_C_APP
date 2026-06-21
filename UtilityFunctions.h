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

struct DeviceParameters {
	VkPhysicalDevice physicalDevice;
	VkDevice logicalDevice;
	VkQueue transferQue;
	VkCommandPool commandPoolTranfers;
	VkSurfaceKHR surface;
};

struct TextureImageStore {
	VkImage image;
	VkImageView textureView;
	VkDeviceMemory memory;
	VkSampler sampler;
};

class Utilityfunctions {

public:
	static QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface);

	//static VkImageView createImageView(DeviceParameters deviceParameters, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, VkImageViewType viewType, uint32_t layerCount);

	static TextureImageStore createTextureImage(DeviceParameters devicePrameters, const std::vector<std::string>& textureFiles, TextureImageStore textureImageStore);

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

	static void createBuffer(VkPhysicalDevice physicalDevice, VkDevice device, VkBuffer& buffer, VkDeviceSize size, VkBufferUsageFlags usage, VkDeviceMemory& memory, VkMemoryPropertyFlags properties);

	static void transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t layerCount, VkCommandPool commandPoolTranfers, VkDevice device, VkQueue transferQueue);

	static void createSingleUseCommandBuffer(VkCommandBuffer& commandBuffer, VkCommandPool commandPoolTranfers, VkDevice device);

	static void awaitSingleUseCommandBuffer(VkCommandBuffer& commandBuffer, VkCommandPool commandPoolTranfers, VkDevice device, VkQueue transferQueue);

	static void copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height, uint32_t layerCount, VkCommandPool commandPoolTranfers, VkDevice device, VkQueue transferQueue);

	static VkImageView createImageView(VkDevice device, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, VkImageViewType viewType, uint32_t layerCount);

private:


};

