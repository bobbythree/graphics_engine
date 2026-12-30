#ifndef SPRITE_H
#define SPRITE_H

#include <stdbool.h>

bool load_sprite(const char *path);
void draw_sprite(int x, int y, int frame_index);

#endif
