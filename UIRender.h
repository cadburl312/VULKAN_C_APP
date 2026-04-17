#pragma once
#include <GLFW/glfw3.h>

class UIRender {
public:
	void createRenderPass();
	void setPhysicalDevice();

private:
	VkRenderPass renderPass;
	VkDevice device;

};