#version 450
#define PI 3.14159265358979323846
//layout(binding = 0) uniform sampler2D texSampler;
layout(binding = 0) uniform sampler2DArray texSampler;
layout(location = 0) in vec3 colour_out;
layout(location = 1) in vec3 normal_out;
layout(location = 2) in vec2 latLon;
layout(location = 3) flat in int textureIndex;
layout(location = 0) out vec4 outColor;

void main()
{
    vec3 lightDir = normalize(vec3(1.0, 0.0, 1.0));

    vec3 normal = normalize(normal_out);
    float diff = max(dot(normal, lightDir), 0.0);
    diff = max(diff, 0.1);

    // radians lat/lon -> UV
    vec2 uv;
    uv.x = (latLon.y + PI) / (2.0 * PI);   // longitude -π..π -> 0..1
    uv.y = (PI * 0.5 - latLon.x) / PI;     // latitude  π/2..-π/2 -> 0..1

    vec3 sampleCoord = vec3(uv, textureIndex);
    vec4 texColor = texture(texSampler, sampleCoord);

    outColor = vec4(texColor.rgb * diff, texColor.a);
}

