#ifndef SPRITE_H
#define SPRITE_H

#include <stdbool.h>

#define FRAME_COUNT 8

bool load_sprite(const char *path);
void draw_sprite(int x, int y, int frame_index, bool flip_x);

#endif
