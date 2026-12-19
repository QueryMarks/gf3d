#ifndef __LEVEL_H__
#define __LEVEL_H__

#include "gfc_audio.h"
#include "SDL_audio.h"

#include "model.h"


typedef struct
{
	GFC_Vector3D playerSpawn;

}Level;

Level* level_test_new();

Level* level_load(const char* filename);

Level* level_new();

void level_save();
void level_free(Level* level);
//don't need level draw, models draw themselves


#endif