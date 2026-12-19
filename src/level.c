#include "simple_logger.h"


#include "simple_json_object.h"

#include "entity.h"
#include "player.h"
#include "enemy.h"
#include "puzzle.h"

#include "level.h"

//simplifying this a lot. level is just a collection of entities at positions, including the ground

void level_save()
{
	slog("saving level");
	SJson* json = sj_object_new();
	SJson* ljson = sj_object_new();


	SJson* entities = entities_for_json();
	sj_object_insert(ljson, "entities", entities);


	sj_object_insert(json, "level", ljson);
	sj_save(json, "maps/saved_level.json");

	sj_object_free(json);
}


Level* level_load(const char* filename)
{
	Level* level = NULL;
	if (!filename)
	{
		slog("level filename not found!");
		return NULL;
	}
	SJson* json = sj_load(filename);
	SJson* ljson;
	level = level_new();
	if (!level) {
		slog("failed to create space for a new world for file %s", filename);
		sj_free(json);
		return NULL;
	}
	ljson = sj_object_get_value(json, "level");

	SJson* entities = sj_object_get_value(ljson, "entities");
	for (int i = 0; i < sj_array_get_count(entities); i++)
	{
		SJson* entity = sj_array_get_nth(entities, i);
		float* entity_position_x = malloc(sizeof(float));
		float* entity_position_y = malloc(sizeof(float));
		float* entity_position_z = malloc(sizeof(float));
		const char* entity_name = malloc(sizeof(char[50]));
		sj_object_get_value_as_float(entity, "pos_x", entity_position_x);
		sj_object_get_value_as_float(entity, "pos_y", entity_position_y);
		sj_object_get_value_as_float(entity, "pos_z", entity_position_z);
		GFC_Vector3D position = gfc_vector3d(
			*entity_position_x, 
			*entity_position_y, 
			*entity_position_z
		);
		entity_name = sj_object_get_value_as_string(entity, "entity");

		if (strcmp(entity_name, "player") == 0)
		{
			player_spawn(position);
		}
		else if (strcmp(entity_name, "enemy") == 0)
		{
			enemy_entity_new(position);
		}
		else if (strcmp(entity_name, "small_platform") == 0)
		{
			make_small_platform(position);
		}
		else if (strcmp(entity_name, "big_platform") == 0)
		{
			make_big_platform(position);
		}
		else if (strcmp(entity_name, "door") == 0)
		{
			wood_door_entity_new(position);
		}
		else if (strcmp(entity_name, "grate_door") == 0)
		{
			grate_door_entity_new(position);
		}
		else if (strcmp(entity_name, "awesome_purple_agumon") == 0)
		{
			awesome_purple_agumon_entity_new(position);
		}
		free(entity_position_x);
		free(entity_position_y);
		free(entity_position_z);
	}
	
	if (!get_player() || get_player()->_inuse != 1)
	{
		player_spawn(gfc_vector3d(0, 0, 10));
	}
	
	sj_free(json);
	return level;
}

Level* level_new()
{
	Level* level;
	level = gfc_allocate_array(sizeof(Level), 1);
	return level;
}

void level_free(Level* level)
{
	free(level);
}

//god i hope this is everything