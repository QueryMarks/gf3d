#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 1) uniform sampler2D texSampler;

layout(location = 0) in vec2 inUV;
layout(location = 1) in vec4 inNormal;
layout(location = 2) in vec4 inColorMod;
layout(location = 3) in vec4 inLightColor;
layout(location = 4) in float inStrength;
layout(location = 5) in vec3 inLightPos;

layout(location = 6) in vec3 inFragPos;

layout(location = 0) out vec4 outColor;


void main()
{
	vec3 norm = normalize(inNormal.xyz);
	vec3 lightDir = normalize(inLightPos - inFragPos);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = diff*inLightColor.xyz;
	
	float ambientStrength = inStrength;
	vec3 inAmbientLight = vec3(1.0,1.0,1.0);
    vec4 texColor = texture(texSampler, inUV);
	vec3 resultAmbient = ambientStrength * inLightColor.xyz;
	
	vec3 resultLight = (resultAmbient + diffuse);
	
    outColor = texColor * inColorMod * vec4(resultLight, 1.0);
}