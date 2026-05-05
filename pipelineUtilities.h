#pragma once
#include <vector>
#include <string>
#define GLFW_INCLUDE_VULKAN 
#include <GLFW/glfw3.h>

class PipelineUtilites {
	
	public:
		static VkShaderModule createShaderModule(const std::vector<char>& code, VkDevice& device);
		static std::vector<char> readFile(const std::string& filename);

	private:

};