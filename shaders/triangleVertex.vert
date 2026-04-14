#version 450
layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 latLon;
layout(location = 0) out vec3 colour_out;
layout(location = 1) out vec3 normal_out;
layout(location = 2) out vec2 latLonData;
layout(location = 3) flat out int textureIndex;

layout(set = 0, binding = 1) uniform UniformBufferObject {
    mat4 view;
    mat4 proj;
    mat4 models[10];
} ubo;

vec2 positions[3] = vec2[] (
	vec2(0.0, -0.5),
	vec2(0.5, 0.5),
	vec2(-0.5, 0.5)
);

vec3 colors[3] = vec3[] (
	vec3(1.0,0,0),
	vec3(0,1.0,0),
	vec3(0,0,1.0)
);

void main() {
	uint idx = min(gl_InstanceIndex, 9u);
	mat4 model = ubo.models[idx]; //ubo.proj * ubo.view *
	
	vec4 tempPos =  ubo.proj * ubo.view * model * vec4(inPosition, 1.0);


	gl_Position = tempPos;
	colour_out =  vec3(1.0,0.0,1.0);
	normal_out = normal;
	latLonData = latLon;
	textureIndex = int(idx) - 1;
}