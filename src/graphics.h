#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "palette.h"
#include <stddef.h>
#include <stdint.h>

#define WIDTH 160
#define HEIGHT 168

extern uint8_t framebuffer[HEIGHT][WIDTH];

typedef struct {
  int x;
  int y;
} Point;

size_t calculate_perspective_line(int vp_x, int vp_y, int end_x, int end_y,
                                  Point *points, size_t capacity);

void put_pixel(int x, int y, ega_color color);
void clear_frame_buffer(ega_color color);
void draw_horizontal_line(int x1, int x2, int y, ega_color color);
void draw_vertical_line(int y1, int y2, int x, ega_color color);
void draw_diagonal_line(int x1, int y1, int x2, int y2, ega_color color);
void draw_line(int x1, int y1, int x2, int y2, ega_color color);
void flood_fill(int x, int y, ega_color old_color, ega_color new_color);

#endif
