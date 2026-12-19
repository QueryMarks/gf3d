#ifndef __ENTITY_H__
#define __ENTITY_H__

#include "gfc_vector.h"
#include "gfc_color.h"


#include "model.h"

typedef struct Entity_S
{
	Uint8			_inuse;
	Model*			model;
	GFC_Vector3D	position;
	GFC_Vector3D	rotation;
	GFC_Vector3D	scale;
	GFC_Matrix4		mat;
	Uint8 removeme;
	Uint8 solid; //0 if not solid, 1 if solid
	GFC_Vector3D	velocity;
	GFC_Color		colorMod;

	//float health;

	Uint8	battling; //0 if not battling. 1 if battling
	void*	rpg_battler;



	int			(*think)(struct Entity_S* self);
	int			(*update)(struct Entity_S* self);
	int			(*draw)(struct Entity_S* self);
	int			(*collide)(struct Entity_S* self, void* collider);
	int			(*postupdate)(struct Entity_S* self);//used for like freeing the entity so it isn't removed halfway through a collider check for example

	void* data;
	void*collider;

	const char* entity_type;
} Entity;


/**
* @brief initialize the entity manager and preallocate a bunch
* @param maxEnts how many entitites can exist at any single moment
**/
void entity_init(Uint32 maxEnts);

/**
* @brief get a blank entity from the system
* @return NULL on error or out of memory, valid pointer otherwise
**/
Entity *entity_new();

/**
* @brief call to clean up an entity after it is no longer needed
**/
void entity_free(Entity *ent);

/**
* @brief run updates on all active entities
**/
void entity_system_update();

/**
* @brief run postupdates on all active entities
**/
void entity_system_postupdate();


/**
* @brief run think on all active entities
**/
void entity_system_think();

/**
* @brief draw all active entities
**/
void entity_system_draw();

//default draw behavior
void entity_draw(Entity* ent);

SJson* entities_for_json();
#endif