#ifndef FONT_H
#define FONT_H

#include "palette.h"
#include <stdint.h>

#define FONT_WIDTH 8
#define FONT_HEIGHT 8
#define TEXT_BUFFER_WIDTH 320

void draw_character(uint8_t buffer[][TEXT_BUFFER_WIDTH], int height, int x,
                    int y, unsigned char character, ega_color color);

void draw_text(uint8_t buffer[][TEXT_BUFFER_WIDTH], int height, int x, int y,
               const char *text, ega_color color);

#endif
