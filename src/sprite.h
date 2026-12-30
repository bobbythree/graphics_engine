#ifndef SPRITE_H
#define SPRITE_H

#include <stdbool.h>
#include <stdint.h>

#define SPRITE_WIDTH 12
#define SPRITE_HEIGHT 24
#define FRAME_COUNT 8
#define SHEET_WIDTH (SPRITE_WIDTH * FRAME_COUNT)

// store the indexed pixels of a sprite sheet
typedef struct {
  uint8_t pixels[SPRITE_HEIGHT][SHEET_WIDTH];
} Sprite;

bool load_sprite(Sprite *sprite, const char *path);

void draw_sprite(const Sprite *sprite, int x, int y, int frame_index,
                 bool flip_x);

#endif
