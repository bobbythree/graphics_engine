#include "picture.h"
#include "graphics.h"
#include "palette.h"

void draw_picture(void) {
  clear_frame_buffer(WHITE);

  // back wall
  draw_horizontal_line(40, 120, 30, BLACK);
  draw_horizontal_line(40, 120, 114, BLACK);
  draw_vertical_line(30, 114, 40, BLACK);
  draw_vertical_line(30, 114, 120, BLACK);

  // ceiling edges
  draw_line(0, 0, 40, 30, BLACK);
  draw_line(159, 0, 120, 30, BLACK);

  // floor edges
  draw_line(0, 167, 40, 114, BLACK);
  draw_line(159, 167, 120, 114, BLACK);

  // fill walls, floor, ceiling
  flood_fill(80, 15, WHITE, DARK_GRAY);
  flood_fill(15, 70, WHITE, DARK_GRAY);
  flood_fill(145, 70, WHITE, DARK_GRAY);
  flood_fill(80, 70, WHITE, LIGHT_GRAY);
  flood_fill(80, 145, WHITE, CYAN);
}
