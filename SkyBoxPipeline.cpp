#include "SkyBoxPipeline.h"


void SkyBoxPipeline::createSkyBoxGraphicsPipeline(const std::string& vertexShader, const std::string& FragmentShader, DeviceParameters deviceParameters)
{
	TextureImageStore texture{};
	texture = Utilityfunctions::createTextureImage(deviceParameters,
		{ "textures/skybox/skybox_BACK.png",
		"textures/skybox/skybox_DOWN.png" ,
		"textures/skybox/skybox_FRONT.png",
		"textures/skybox/skybox_LEFT.png",
		"textures/skybox/skybox_RIGHT.png",
		"textures/skybox/skybox_UP.png" },
		texture);

	texture.textureView = Utilityfunctions::createImageView(deviceParameters.logicalDevice, texture.image, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_VIEW_TYPE_CUBE, 6); //TODO MOVE TO STANDARD

	//Utilityfunctions::createImageView(deviceParameters, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_VIEW_TYPE_2D_ARRAY, 6);
}

void SkyBoxPipeline::createCubemapSampler(DeviceParameters deviceParameters, TextureImageStore& textureImageStore)
{
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(deviceParameters.physicalDevice, &properties);

    VkSamplerCreateInfo samplerInfo{};
    samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;

    samplerInfo.magFilter = VK_FILTER_LINEAR;
    samplerInfo.minFilter = VK_FILTER_LINEAR;

    //  IMPORTANT: no repeating on cubemaps
    samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;

    // Optional (can disable for skybox)
    samplerInfo.anisotropyEnable = VK_FALSE;
    samplerInfo.maxAnisotropy = 1.0f;

    samplerInfo.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK;

    samplerInfo.unnormalizedCoordinates = VK_FALSE;

    samplerInfo.compareEnable = VK_FALSE;
    samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;

    samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;

    samplerInfo.mipLodBias = 0.0f;

    // 👇 If no mipmaps:
    samplerInfo.minLod = 0.0f;
    samplerInfo.maxLod = 0.0f;

    // 👇 If you DO use mipmaps instead:
    // samplerInfo.maxLod = mipLevels;

    if (vkCreateSampler(deviceParameters.logicalDevice, &samplerInfo, nullptr, &textureImageStore.sampler) != VK_SUCCESS)
    {
        throw std::runtime_error("failed to create cubemap sampler!");
    }
}

void SkyBoxPipeline::getVertexBuffer()
{

}

void SkyBoxPipeline::getDescriptorSet()
{
}

void SkyBoxPipeline::createVertexBuffer()
{
    std::vector<VertexSkyBox> skyboxVertices = {
        // positions only

        // back face (-Z)
        {{-1.0f, -1.0f, -1.0f}},
        {{ 1.0f,  1.0f, -1.0f}},
        {{ 1.0f, -1.0f, -1.0f}},
        {{ 1.0f,  1.0f, -1.0f}},
        {{-1.0f, -1.0f, -1.0f}},
        {{-1.0f,  1.0f, -1.0f}},

        // front face (+Z)
        {{-1.0f, -1.0f,  1.0f}},
        {{ 1.0f, -1.0f,  1.0f}},
        {{ 1.0f,  1.0f,  1.0f}},
        {{ 1.0f,  1.0f,  1.0f}},
        {{-1.0f,  1.0f,  1.0f}},
        {{-1.0f, -1.0f,  1.0f}},

        // left face (-X)
        {{-1.0f,  1.0f,  1.0f}},
        {{-1.0f,  1.0f, -1.0f}},
        {{-1.0f, -1.0f, -1.0f}},
        {{-1.0f, -1.0f, -1.0f}},
        {{-1.0f, -1.0f,  1.0f}},
        {{-1.0f,  1.0f,  1.0f}},

        // right face (+X)
        {{ 1.0f,  1.0f,  1.0f}},
        {{ 1.0f, -1.0f, -1.0f}},
        {{ 1.0f,  1.0f, -1.0f}},
        {{ 1.0f, -1.0f, -1.0f}},
        {{ 1.0f,  1.0f,  1.0f}},
        {{ 1.0f, -1.0f,  1.0f}},

        // bottom face (-Y)
        {{-1.0f, -1.0f, -1.0f}},
        {{ 1.0f, -1.0f, -1.0f}},
        {{ 1.0f, -1.0f,  1.0f}},
        {{ 1.0f, -1.0f,  1.0f}},
        {{-1.0f, -1.0f,  1.0f}},
        {{-1.0f, -1.0f, -1.0f}},

        // top face (+Y)
        {{-1.0f,  1.0f, -1.0f}},
        {{ 1.0f,  1.0f,  1.0f}},
        {{ 1.0f,  1.0f, -1.0f}},
        {{ 1.0f,  1.0f,  1.0f}},
        {{-1.0f,  1.0f, -1.0f}},
        {{-1.0f,  1.0f,  1.0f}},
    };
}

void SkyBoxPipeline::createDescriptorSetLayout()
{
}

void SkyBoxPipeline::createDescriptorSet()
{
}
