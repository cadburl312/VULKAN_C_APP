
#pragma once


#include <iostream>
#include <vector>
#include <cstddef>
#include "UniformBufferObject.h"
#define GLFW_INCLUDE_VULKAN   // must come before glfw3.h
#include <GLFW/glfw3.h>


class BasicRender {
    
public:
    void CheckInit();
    VkCommandBuffer& getCommandBuffer();
    void createImageViews();
    void setSwapChainImages(std::vector<VkImage>& swapChainImages);
    void setFormat(VkFormat format);
    void setDevice(VkDevice device);
    void setExtent(VkExtent2D extent);
    void setSurface(VkSurfaceKHR surface);
    void setPhysicalDevice(VkPhysicalDevice physicalDevice);
    void setSwapChain(VkSwapchainKHR swapChain);
    void setGraphicsQueue(VkQueue graphicsQueue);
    void setPresentQueue(VkQueue presentQueue);
    void setTranferQueue(VkQueue transferQueue);
    void setSwapChainImageViews(std::vector <VkImageView> swapChainImageViews);
    void cleanUp();
    void createGraphicsPipeline();
    void createRenderPass();
    void createFrameBuffers();
    void createCommandPool();
    void createCommandBuffer();
    void createVertexBuffer();
    void createBuffer(VkBuffer& buffer, VkDeviceSize size, VkBufferUsageFlags usage, VkDeviceMemory& memory, VkMemoryPropertyFlags properties);
    void createIndexBuffer();
    void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);
    void createSyncObjects();
    void drawFrame();
    VkVertexInputBindingDescription createDescriptionBinding();
    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
    void setMap();
    void createDepthResource();
    VkFormat findSupportedFormat(const std::vector<VkFormat>& candidates, VkImageTiling tiling, VkFormatFeatureFlags features);
    VkFormat findDepthFormat();
    bool hasStencilComponent(VkFormat format); //TODO re factor 
    void createTextureImage(const std::vector<std::string>& textureFiles);
    void transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t layerCount);
    void copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height, uint32_t layerCount);
    void createTextureImageView(uint32_t layers);
    void createTextureSampler();
    void createDescriptorSetLayout();
    void createDescriptorSets();
    void copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);
    void createUniformBuffers();
    void awaitSingleUseCommandBuffer(VkCommandBuffer& commandBuffer);
    void updateUniformBuffer(UniformBufferObject& uniformBufferObject);
    void createSingleUseCommandBuffer(VkCommandBuffer& commandBuffer);
    const std::vector<VkImageView>& getSwapChainImageViews() const;

    //void initialiseImage(VkDevice device, VkImageCreateInfo& imageInfo, VkImage& image, VkPhysicalDevice physicalDevice, VkMemoryPropertyFlags properties, VkDeviceMemory& imageMemory);
    

    
private:
    
    std::vector<VkImageView> swapChainImageViews;
    std::vector<VkImage> swapChainImages;
    VkFormat format; 
    VkDevice device;
    VkPhysicalDevice physicalDevice; 
    VkExtent2D extent;
    VkSurfaceKHR surface;
    VkSwapchainKHR swapChain;
    VkQueue graphicsQueue;
    VkQueue presentQueue;
    VkQueue transferQueue;
    VkMemoryRequirements memRequirements;
    static std::vector<char> readFile(const std::string& filename);
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    VkBuffer textureBuffer;
    VkDeviceMemory textureBufferMemory;
    VkImage depthImage;
    VkDeviceMemory depthImageMemory;
    VkImageView depthImageView;
    VkImageView createImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, VkImageViewType viewType, uint32_t layerCount);
    VkImage textureImage;
    VkDeviceMemory textureImageMemory;
    VkImageView textureImageView;
    VkSampler textureSampler;
    VkDescriptorSetLayout descriptorSetLayout;
    
    VkDescriptorPool descriptorPool;
    VkDescriptorSet descriptorSet;
    VkBuffer uniformBuffers;
    VkDeviceMemory uniformBuffersMemory;
    void* uniformBuffersMapped;

};

