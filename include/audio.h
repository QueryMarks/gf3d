#ifndef __AUDIO_H__
#define __AUDIO_H__

#include <SDL.h>

#include "gfc_types.h"

//pretty much entirely lifted from my audio setup last semester
//which i learned using https://lazyfoo.net/SDL_tutorials/lesson11/index.php
//if it ain't broke et cetera et cetera ad infinitum ad astra

void audio_init();

void audio_music_play(const char* path);
void audio_sfx_play(const char* path);

#endif