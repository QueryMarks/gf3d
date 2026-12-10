
#include "gf3d_buffers.h"

#include "gfc_vector.h"

#include "gf3d_vgraphics.h"

#include "particle.h"

#define PARTICLE_ATTRIBUTE_COUNT 1

typedef struct
{
	Particle* particleList;
	Uint32 maxParticles;
	Pipeline* pipe;
	VkDevice device;
	VkVertexInputAttributeDescription attributeDescriptions[PARTICLE_ATTRIBUTE_COUNT];
	VkVertexInputBindingDescription bindingDescription;
	//below is used for our awesome reusable triangle shape. reduce reuse recycle
	VkBuffer triangleBuffer;
	VkDeviceMemory triangleBufferMemory;
}ParticleManager;

static ParticleManager particle_manager = { 0 };


//forward declares teehee

Uint8 particle_triangle_buffer_create();

void particle_think(Particle* particle);
void particle_update(Particle* particle);
void particle_draw(Particle* particle);
//end the forward declares


void particle_close() {
	int i;
	if (!particle_manager.particleList)return;
	for (i = 0; i < particle_manager.maxParticles; i++) {
		if (particle_manager.particleList[i]._inuse)particle_free(&particle_manager.particleList[i]);
	}
	free(particle_manager.particleList);
	memset(&particle_manager, 0, sizeof(particle_manager));
}
void particle_system_init(Uint32 maxParticles)
{
	if (!maxParticles)
	{
		slog("no max particles set, failed to init");
		return;
	}
	particle_manager.particleList = gfc_allocate_array(sizeof(Particle), maxParticles);
	if (!particle_manager.particleList)
	{
		slog("failed to allocate particle list for %i particles!!!!! ", maxParticles);
		return;
	}
	particle_manager.maxParticles = maxParticles;
	slog("particle system initialized!!!");
	atexit(particle_close);

	//vulkan stuff BEGIN!!!


	particle_manager.attributeDescriptions[0].binding = 0;
	particle_manager.attributeDescriptions[0].location = 0;
	particle_manager.attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
	particle_manager.attributeDescriptions[0].offset = 0;

	particle_manager.bindingDescription.binding = 0;
	particle_manager.bindingDescription.stride = sizeof(GFC_Vector3D);
	particle_manager.bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

	particle_manager.device = gf3d_vgraphics_get_default_logical_device();


	//we're only drawing triangles with our particle system, and all of them will be the same, essentially
	//we can create one single triangle shape now so we only have to worry about position and color etc later
	particle_triangle_buffer_create();



	particle_manager.pipe = gf3d_pipeline_create_from_config(
		particle_manager.device,
		"config/particle_pipeline.cfg",
		gf3d_vgraphics_get_view_extent(),
		maxParticles,
		&particle_manager.bindingDescription,
		particle_manager.attributeDescriptions,
		PARTICLE_ATTRIBUTE_COUNT,
		sizeof(ParticleUBO),
		VK_INDEX_TYPE_UINT32
	);
	if (!particle_manager.pipe)
	{
		slog("failed to create the particle pipeline");
		return;
	}
	else
	{

		slog("particle pipeline and system initiated hopefully");
	}
}

Uint8 particle_triangle_buffer_create() {
	//basically this entire function is just ripped from gf3d_primitive_buffer_create. i hope it work
	Uint32 bufferSize = 0;
	VkBuffer stagingBuffer;
	VkDeviceMemory stagingBufferMemory;
	VkDevice device = particle_manager.device;
	//may remove below line
	void* data = NULL;

	GFC_Vector3D verts[] = {
		gfc_vector3d(0, 0, 0.3),
		gfc_vector3d(0.2, 0, 0),
		gfc_vector3d(-0.2, 0, 0)
	};
	bufferSize = sizeof(verts);

	gf3d_buffer_create(
		bufferSize,
		VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
		VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
		&stagingBuffer,
		&stagingBufferMemory
	);
	vkMapMemory(
		device,
		stagingBufferMemory,
		0,
		bufferSize,
		0,
		&data
	);
	memcpy(data, verts, (size_t)bufferSize);
	vkUnmapMemory(device, stagingBufferMemory);

	gf3d_buffer_create(
		bufferSize,
		VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
		VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
		&particle_manager.triangleBuffer,
		&particle_manager.triangleBufferMemory
	);

	gf3d_buffer_copy(stagingBuffer, particle_manager.triangleBuffer, bufferSize);

	vkDestroyBuffer(device, stagingBuffer, NULL);
	vkFreeMemory(device, stagingBufferMemory, NULL);

	//done!
	return 1;

}

Particle* particle_new() 
{
	if (!particle_manager.particleList)
	{
		slog("no particle manager set up yet");
		return NULL;
	}
	slog("creating particle before for loop");
	int i;
	for (i = 0; i < particle_manager.maxParticles; i++)
	{

		if (particle_manager.particleList[i]._inuse)continue;
		particle_manager.particleList[i]._inuse = 1;
		particle_manager.particleList[i].size = 1;
		particle_manager.particleList[i].color = GFC_COLOR_WHITE;
		particle_manager.particleList[i].accel = gfc_vector3d(0,0,0);
		particle_manager.particleList[i].velocity = gfc_vector3d(0, 0, 0);
		particle_manager.particleList[i].timer = 120;
		particle_manager.particleList[i].position = gfc_vector3d(0, 0, 0);
		slog("created a particle successfully");
		return &particle_manager.particleList[i];
	}

	return NULL;
}

void particle_system_draw() {
	int i;
	for (i = 0; i < particle_manager.maxParticles; i++) {
		if (!particle_manager.particleList[i]._inuse)continue;
		particle_draw(&particle_manager.particleList[i]);
	}
}

void particle_system_think() {
	int i;
	for (i = 0; i < particle_manager.maxParticles; i++) {
		if (!particle_manager.particleList[i]._inuse)continue;
		particle_think(&particle_manager.particleList[i]);
	}
}

void particle_system_update() {
	int i;
	for (i = 0; i < particle_manager.maxParticles; i++) {
		if (!particle_manager.particleList[i]._inuse)continue;
		particle_update(&particle_manager.particleList[i]);
	}
}


void particle_draw(Particle* particle)
{
	if ((!particle) || (!particle->_inuse))return;
	//draw logic here
	//set up our ubo
	ParticleUBO ubo = { 0 };
	gfc_matrix4_from_vectors(
		ubo.model,
		particle->position,
		gfc_vector3d(0, 0, 0),
		gfc_vector3d(particle->size, particle->size, particle->size)
	);

	GFC_Matrix4 view;
	GFC_Matrix4 projection;

	gf3d_vgraphics_get_view(&view);
	memcpy(ubo.view, view, sizeof(GFC_Matrix4));

	gf3d_vgraphics_get_projection_matrix(&projection);
	memcpy(ubo.proj, projection, sizeof(GFC_Matrix4));

	ubo.color = gfc_color_to_vector4f(particle->color);

	gf3d_pipeline_queue_render(
		particle_manager.pipe,
		particle_manager.triangleBuffer,
		3, //cause it's a triangle, change this if we're not gonna do triangle only mode later
		VK_NULL_HANDLE,
		&ubo,
		NULL
	);

}

void particle_think(Particle* particle)
{
	gfc_vector3d_add(particle->velocity, particle->velocity, particle->accel);
	return;
}

void particle_update(Particle* particle) 
{
	gfc_vector3d_add(particle->position, particle->position, particle->velocity);
	if (particle->timer > 0)
	{
		particle->timer--;
		if (particle->timer == 0)
		{
			particle_free(particle);
		}
	}
	
}

void particle_free(Particle* particle)
{
	if (!particle)return;
	if (!particle->_inuse)return;
	memset(particle, 0, sizeof(Particle));
}
