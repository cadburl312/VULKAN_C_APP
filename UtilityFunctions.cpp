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
#include "stb_image.h"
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


//VkImageView Utilityfunctions::createImageView(DeviceParameters deviceParameters, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, VkImageViewType viewType, uint32_t layerCount) {
//    //VK_IMAGE_VIEW_TYPE_2D
//    VkImageViewCreateInfo viewInfo{};
//    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
//    viewInfo.image = image;
//    viewInfo.viewType = viewType;
//    viewInfo.format = format;
//    viewInfo.subresourceRange.aspectMask = aspectFlags;
//    viewInfo.subresourceRange.baseMipLevel = 0;
//    viewInfo.subresourceRange.levelCount = 1;
//    viewInfo.subresourceRange.baseArrayLayer = 0;
//    viewInfo.subresourceRange.layerCount = layerCount;
//
//    VkImageView imageView;
//    if (vkCreateImageView(deviceParameters.logicalDevice, &viewInfo, nullptr, &imageView) != VK_SUCCESS) {
//        throw std::runtime_error("failed to create image view!");
//    }
//
//    return imageView;
//}

TextureImageStore Utilityfunctions::createTextureImage(DeviceParameters deviceParameters, const std::vector<std::string>& textureFiles, TextureImageStore textureImageStore)
{ //TODO FIX THIS PROCESSES

    std::vector<stbi_uc*> allPixels;
    VkDeviceSize textureSize = 0;
    std::vector<VkDeviceSize> layerSize;
    int width, height, channels;


    for (int i = 0; i < textureFiles.size(); i++) {

        //stbi_uc* pixels = stbi_load("textures/8k_earth_daymap.jpg", &width, &height, &channels, STBI_rgb_alpha);
        stbi_uc* pixels = stbi_load(textureFiles[i].c_str(), &width, &height, &channels, STBI_rgb_alpha);
        textureSize += width * height * 4;

        if (!pixels) {
            throw::std::runtime_error("failed to load image texture");
        }


        allPixels.push_back(pixels);
        layerSize.push_back(width * height * 4);
    }

    VkBuffer stagingBuffer;
    VkDeviceMemory stagingBufferMemory;

    createBuffer(deviceParameters.physicalDevice, deviceParameters.logicalDevice, stagingBuffer, textureSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT, stagingBufferMemory, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    vkBindBufferMemory(deviceParameters.logicalDevice, stagingBuffer, stagingBufferMemory, 0);


    void* data;
    vkMapMemory(deviceParameters.logicalDevice, stagingBufferMemory, 0, textureSize, 0, &data);
    size_t offset = 0;


    for (int i = 0; i < textureFiles.size(); i++) {
        memcpy((char*)data + (offset), allPixels[i], static_cast<size_t>(layerSize[i]));
        stbi_image_free(allPixels[i]);
        offset += static_cast<size_t>(layerSize[i]);
        std::cout << "\n i have completed?";
    }


    vkUnmapMemory(deviceParameters.logicalDevice, stagingBufferMemory);

    Utilityfunctions::createImage(deviceParameters.physicalDevice, deviceParameters.logicalDevice, width, height, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_TILING_OPTIMAL, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, textureImageStore.image, textureImageStore.memory, textureFiles.size());
    std::cout << "this is after";

    transitionImageLayout(textureImageStore.image, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, textureFiles.size(), deviceParameters.commandPoolTranfers, deviceParameters.logicalDevice, deviceParameters.transferQue);
    copyBufferToImage(stagingBuffer, textureImageStore.image, static_cast<uint32_t>(width), static_cast<uint32_t>(height), textureFiles.size(), deviceParameters.commandPoolTranfers, deviceParameters.logicalDevice, deviceParameters.transferQue);
    transitionImageLayout(textureImageStore.image, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, textureFiles.size(), deviceParameters.commandPoolTranfers, deviceParameters.logicalDevice, deviceParameters.transferQue);

    GraphicsQueues queues = Utilityfunctions::findAllQueueFamilies(deviceParameters.physicalDevice, deviceParameters.surface);

    VkCommandBuffer commandBuffer;
    createSingleUseCommandBuffer(commandBuffer, deviceParameters.commandPoolTranfers, deviceParameters.logicalDevice);
    VkImageMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    barrier.srcQueueFamilyIndex = queues.parallelTransferQue->graphicsFamily.value();
    barrier.dstQueueFamilyIndex = queues.graphicsQue.graphicsFamily.value();
    barrier.image = textureImageStore.image;
    barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    barrier.subresourceRange.baseMipLevel = 0;
    barrier.subresourceRange.levelCount = 1;
    barrier.subresourceRange.baseArrayLayer = 0;
    barrier.subresourceRange.layerCount = 1;
    barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

    vkCmdPipelineBarrier(
        commandBuffer,
        VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
        0,
        0, nullptr,
        0, nullptr,
        1, &barrier
    );
    //transferImageFunctrion
    awaitSingleUseCommandBuffer(commandBuffer, deviceParameters.commandPoolTranfers,
        deviceParameters.logicalDevice, deviceParameters.transferQue);

    return textureImageStore;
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

void Utilityfunctions::createBuffer(VkPhysicalDevice physicalDevice, VkDevice device,VkBuffer& buffer, VkDeviceSize size, VkBufferUsageFlags usage, VkDeviceMemory& memory, VkMemoryPropertyFlags properties)
{
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    //printVertexPositionsCSV(map);
    //exit(1);
    bufferInfo.size = size; //sizeof(map.vertices[0]) * map.vertices.size();
    //std::cout << sizeof(map.vertices[0]) * map.vertices.size();

    bufferInfo.usage = usage;//VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(device, &bufferInfo, nullptr, &buffer) != VK_SUCCESS) {
        throw std::runtime_error("failed to create vertex buffer!");
    }

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(device, buffer, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = findMemoryTypeBetter(physicalDevice,memRequirements.memoryTypeBits, properties);

    //std::cout << "\n memory dump \n";

    //std::cout << "\n memory dump ^ \n";


    if (vkAllocateMemory(device, &allocInfo, nullptr, &memory) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate vertex buffer memory!");
    }
}

void Utilityfunctions::transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t layerCount, VkCommandPool commandPoolTranfers, VkDevice device, VkQueue transferQueue) {
    VkCommandBuffer commandBuffer;

    createSingleUseCommandBuffer(commandBuffer, commandPoolTranfers, device);

    VkImageMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.oldLayout = oldLayout;
    barrier.newLayout = newLayout;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    barrier.subresourceRange.baseMipLevel = 0;
    barrier.subresourceRange.levelCount = 1;
    barrier.subresourceRange.baseArrayLayer = 0;
    barrier.subresourceRange.layerCount = layerCount;

    VkPipelineStageFlags sourceStage;
    VkPipelineStageFlags destinationStage;

    if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) {
        barrier.srcAccessMask = 0;
        barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

        sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
        destinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
    }
    else if (oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

        sourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    }
    else {
        throw std::invalid_argument("unsupported layout transition!");
    }

    vkCmdPipelineBarrier(
        commandBuffer,
        sourceStage, destinationStage,
        0,
        0, nullptr,
        0, nullptr,
        1, &barrier
    );

    awaitSingleUseCommandBuffer(commandBuffer, commandPoolTranfers, device, transferQueue);
}

void Utilityfunctions::createSingleUseCommandBuffer(VkCommandBuffer& commandBuffer, VkCommandPool commandPoolTranfers, VkDevice device)
{
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = commandPoolTranfers;
    allocInfo.commandBufferCount = 1;


    vkAllocateCommandBuffers(device, &allocInfo, &commandBuffer);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vkBeginCommandBuffer(commandBuffer, &beginInfo);
}

void Utilityfunctions::awaitSingleUseCommandBuffer(VkCommandBuffer& commandBuffer, VkCommandPool commandPoolTranfers, VkDevice device, VkQueue transferQueue)
{
    vkEndCommandBuffer(commandBuffer);
    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &commandBuffer;
    

    vkQueueSubmit(transferQueue, 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(transferQueue); //TODO, THIS SHOULD BE MODIFIED TO ALLOW FOR PARALLEL EXEC
    vkFreeCommandBuffers(device, commandPoolTranfers, 1, &commandBuffer);
}

void  Utilityfunctions::copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height, uint32_t layerCount, VkCommandPool commandPoolTranfers, VkDevice device, VkQueue transferQueue) {
    VkCommandBuffer commandBuffer;
    Utilityfunctions::createSingleUseCommandBuffer(commandBuffer, commandPoolTranfers, device);

    VkBufferImageCopy region{};
    region.bufferOffset = 0;
    region.bufferRowLength = 0;
    region.bufferImageHeight = 0;
    region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.imageSubresource.mipLevel = 0;
    region.imageSubresource.baseArrayLayer = 0;
    region.imageSubresource.layerCount = layerCount;
    region.imageOffset = { 0, 0, 0 };
    region.imageExtent = {
        width,
        height,
        1
    };

    vkCmdCopyBufferToImage(commandBuffer, buffer, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

    Utilityfunctions::awaitSingleUseCommandBuffer(commandBuffer, commandPoolTranfers, device, transferQueue);
}

VkImageView Utilityfunctions::createImageView(VkDevice device, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, VkImageViewType viewType, uint32_t layerCount) {
    //VK_IMAGE_VIEW_TYPE_2D
    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.image = image;
    viewInfo.viewType = viewType;
    viewInfo.format = format;
    viewInfo.subresourceRange.aspectMask = aspectFlags;
    viewInfo.subresourceRange.baseMipLevel = 0;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.baseArrayLayer = 0;
    viewInfo.subresourceRange.layerCount = layerCount;

    VkImageView imageView;
    if (vkCreateImageView(device, &viewInfo, nullptr, &imageView) != VK_SUCCESS) {
        throw std::runtime_error("failed to create image view!");
    }

    return imageView;
}