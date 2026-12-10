#ifndef __PARTICLE_H__
#define __PARTICLE_H__
#include "simple_logger.h"
#include <vulkan/vulkan.h>

#include "gf3d_pipeline.h"
#include "gfc_color.h"
#include "gfc_matrix.h"
#include "gfc_vector.h"


typedef struct
{
	GFC_Matrix4 model; //going to put size and position in the same spot here
	GFC_Matrix4 view;
	GFC_Matrix4 proj;
	GFC_Vector4D color;
	float _padding[12]; //same deal as model and sprite for my evil stupid stupid evil graphics card
}ParticleUBO;

typedef struct Particle_S {
	Uint8		_inuse;
	int timer;
	GFC_Vector3D position;
	GFC_Vector3D velocity;
	GFC_Vector3D accel;
	GFC_Color color;
	float size;
}Particle;

typedef struct {
	VkBuffer particleBuffer;
	VkDeviceMemory particleDeviceMemory;
}ParticlePrimitive;


void particle_system_init(Uint32 particleCount);
Pipeline* particle_get_pipeline();


void particle_queue_render(Particle* particle, GFC_Matrix4 mat, GFC_Color colormod);


Particle* particle_new();
void particle_free(Particle* particle);
void particle_delete(Particle* particle);

void particle_system_think();
void particle_system_update();
void particle_system_draw();


#endif