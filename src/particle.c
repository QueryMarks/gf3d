#include "particle.h"

typedef struct
{
	Particle* particleList;
	Uint32 maxParticles;
}ParticleManager;

static ParticleManager particle_manager = { 0 };


void particle_think(Particle* particle);
void particle_update(Particle* particle);
void particle_draw(Particle* particle);

void particle_close() {
	int i;
	if (!particle_manager.particleList)return;
	for (i = 0; i < particle_manager.maxParticles; i++) {
		if (particle_manager.particleList[i]._inuse)particle_free(&particle_manager.particleList[i]);
	}
	free(particle_manager.particleList);
	memset(&particle_manager, 0, sizeof(particle_manager));
}
void particle_init(Uint32 maxParticles)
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
		particle_manager.particleList[i]._inuse = 1;
		particle_manager.particleList[i].size = 1;
		particle_manager.particleList[i].color = GFC_COLOR_WHITE;
		particle_manager.particleList[i].accel = gfc_vector3d(0,0,0);
		particle_manager.particleList[i].velocity = gfc_vector3d(1, 1, 1);
		particle_manager.particleList[i].timer = 120;
		particle_manager.particleList[i].position = gfc_vector3d(0, 0, 0);
		return &particle_manager.particleList[i];
	}

	return NULL;
}

void particle_draw(Particle* particle)
{
	if ((!particle) || (!particle->_inuse))return;
	//draw logic here
}

void particle_think(Particle* particle)
{
	gfc_vector3d_add(particle->velocity, particle->velocity, particle->accel);
	return;
}

void particle_update(Particle* particle) 
{
	gfc_vector3d_add(particle->position, particle->position, particle->velocity);
}

void particle_free(Particle* particle)
{
	if (!particle)return;
	if (!particle->_inuse)return;
	memset(particle, 0, sizeof(Particle));
}
