#include "picture.h"
#include "graphics.h"
#include "palette.h"

void draw_picture(void) {
  clear_frame_buffer(WHITE);

  // draw horizon
  draw_horizontal_line(0, WIDTH - 1, 100, BLACK);

  // fill sky and ground
  flood_fill(80, 50, WHITE, BLUE);
  flood_fill(80, 130, WHITE, GREEN);

  // draw mountains
  draw_line(0, 100, 35, 35, BLACK);
  draw_line(35, 35, 70, 100, BLACK);
  flood_fill(35, 70, BLUE, DARK_GRAY);

  draw_line(70, 100, 105, 35, BLACK);
  draw_line(105, 35, 140, 100, BLACK);
  flood_fill(105, 70, BLUE, DARK_GRAY);

  draw_line(140, 100, 175, 35, BLACK);
  draw_line(175, 35, 210, 100, BLACK);
  flood_fill(155, 85, BLUE, DARK_GRAY);
}
