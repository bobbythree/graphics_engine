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

  // draw cabin
  // walls
  draw_horizontal_line(60, 100, 128, BLACK);
  draw_horizontal_line(60, 100, 155, BLACK);
  draw_vertical_line(128, 155, 60, BLACK);
  draw_vertical_line(128, 155, 100, BLACK);

  // fill the walls
  flood_fill(80, 140, GREEN, BROWN);

  // roof
  draw_line(60, 128, 80, 108, BLACK);
  draw_line(80, 108, 100, 128, BLACK);

  // fill the roof
  flood_fill(80, 120, GREEN, RED);

  // door
  draw_horizontal_line(77, 83, 145, BLACK);
  draw_vertical_line(145, 155, 77, BLACK);
  draw_vertical_line(145, 155, 83, BLACK);

  // fill door
  flood_fill(80, 150, BROWN, DARK_GRAY);
}
