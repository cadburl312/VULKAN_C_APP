#version 450

layout(binding = 0) uniform sampler2D texSampler;

layout(location = 0) in vec2 textureIndex;
layout(location = 0) out vec4 outColor;

void main() 
{
    float alpha = texture(texSampler, textureIndex).r;

    outColor = vec4(alpha, alpha, alpha, alpha);
}