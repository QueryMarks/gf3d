#version 450
#extension GL_ARB_separate_shader_objects : enable

struct ModelUBO{
	mat4 model;
	mat4 view;
	mat4 proj;
	vec4 color;
};

struct LightUBO{
	vec4 color;
	vec4 position;
	float strength;

};


layout(binding = 0) uniform UniformBufferObject
{
	ModelUBO model;
	LightUBO light;
}ubo;


out gl_PerVertex
{
	vec4 gl_Position;
};

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inUV;

layout(location = 0) out vec2 outUV;
layout(location = 1) out vec4 outNormal;
layout(location = 2) out vec4 outColorMod;
layout(location = 3) out vec4 outLightColor;
layout(location = 4) out float outLightStrength;
layout(location = 5) out vec3 outLightPos;
layout(location = 6) out vec3 outFragPos;

void main()
{
	outUV = inUV;
	mat3 evilNormalTransposeMatrix = transpose(inverse(mat3(ubo.model.model)));
	outNormal = vec4(evilNormalTransposeMatrix*inNormal,0);
	outColorMod = ubo.model.color;
	outLightColor = ubo.light.color;
	outLightStrength = ubo.light.strength;
	gl_Position = ubo.model.proj * ubo.model.view * ubo.model.model * vec4(inPosition,1.0);
	outFragPos = vec3(ubo.model.model * vec4(inPosition, 1.0));
	outLightPos = ubo.light.position.xyz;
}