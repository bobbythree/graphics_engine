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

  // draw mountain
  draw_line(10, 100, 45, 35, BLACK);
  draw_line(45, 35, 80, 100, BLACK);

  flood_fill(45, 75, BLUE, DARK_GRAY);
}
