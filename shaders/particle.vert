#version 450
#extension GL_ARB_separate_shader_objects : enable

layout (binding = 0) uniform UniformBufferObject
{
	mat4 particle;
	mat4 view;
	mat4 proj;
	vec4 color;
}ubo;

out gl_PerVertex
{
	vec4 gl_Position;
};

layout (location = 0) in vec3 inPosition;
layout(location = 0) out vec4 outColor;

void main()
{
	outColor = ubo.color;
	gl_Position = ubo.proj * ubo.view * ubo.particle * vec4(inPosition,1.0);
}