#pragma once
#include <iostream>
#include <vector>
#include <cstddef>
#include "UniformBufferObject.h"
#define GLFW_INCLUDE_VULKAN   // must come before glfw3.h
#include <GLFW/glfw3.h>

class UIRender {
public:

	void createCommandPool();

	void createCommandBuffer();

	void createRenderPass();
	void setPhysicalDevice(VkDevice device);
	void setFormat(VkFormat format);
	void createFrameBuffers();
	void setExtent(VkExtent2D extent);

	void setSwapChainImages(const std::vector<VkImageView>& swapChainImageViews);

	void setPhysicalDevice(VkPhysicalDevice physicalDevice);
	void setSurface(VkSurfaceKHR surface);
	void createGraphicsPipeline();
	void setDevice(VkDevice device);

	VkVertexInputBindingDescription createDescriptionBinding();

	void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);

	void createSyncObjects();

	void drawFrame();

	VkCommandBuffer& getCommandBuffer();

	void setGraphicsQueue(VkQueue graphicsQueue);

	void setSwapChain(VkSwapchainKHR swapChain);

	void setPresentQueue(VkQueue presentQueue);

	void createTextTextureImage();
	void createTextureImageView(uint32_t layers);
	void createTextureSampler();
	void setTranferQueue(VkQueue transferQueue);
	void createDescriptorSetLayout();
	void createDescriptorSets();

private:
	VkRenderPass renderPass;
	VkDevice device;
	VkFormat format;
	VkExtent2D extent;
	std::vector<VkImageView> swapChainImageViews;
	std::vector<VkFramebuffer> swapChainFramebuffers;
	VkPipeline graphicsPipeline;
	VkPipelineLayout pipelineLayout;
	VkDescriptorSetLayout descriptorSetLayout;
	VkCommandPool commandPool;
	VkCommandBuffer commandBuffer;
	VkPhysicalDevice physicalDevice;
	VkSurfaceKHR surface;
	VkCommandPool commandPoolTranfers;
	VkSemaphore imageReadySemaphore;
	VkSemaphore RenderFinishedSemaphore;
	VkFence inFlightFence;
	VkQueue graphicsQueue;
	VkSwapchainKHR swapChain;
	VkQueue presentQueue;
	VkImage textureImage;
	VkDeviceMemory textureImageMemory;
	VkImageView textureImageView;
	VkSampler textureSampler;
	VkQueue transferQueue;
	VkDescriptorPool descriptorPool;
	VkDescriptorSet descriptorSet;

};