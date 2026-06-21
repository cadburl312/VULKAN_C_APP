#pragma once

#include <iostream>
#include <vector>
#include <cstddef>
#include "UniformBufferObject.h"
#define GLFW_INCLUDE_VULKAN   // must come before glfw3.h
#include <GLFW/glfw3.h>
#include "UtilityFunctions.h"

struct VertexSkyBox {
	glm::vec3 position;
};

class SkyBoxPipeline {
public:
	void createSkyBoxGraphicsPipeline(const std::string& vertexShader, const std::string& FragmentShader, DeviceParameters deviceParameters);
	void createCubemapSampler(DeviceParameters deviceParameters, TextureImageStore& textureImageStore);
	
	void getVertexBuffer();
	void getDescriptorSet();
private:
	
	void createVertexBuffer();
	void createDescriptorSetLayout();
	void createDescriptorSet();
};
