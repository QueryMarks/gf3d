#ifndef __PUZZLE_H__
#define __PUZZLE_H__

#include "entity.h"
#include "gfc_types.h"

Entity* wood_door_entity_new(GFC_Vector3D position);
Entity* grate_door_entity_new(GFC_Vector3D position);

Entity* awesome_purple_agumon_entity_new(GFC_Vector3D position);

Entity* make_platform(GFC_Vector3D position, GFC_Vector3D scale);
Entity* make_small_platform(GFC_Vector3D position);
Entity* make_big_platform(GFC_Vector3D position);

#endif