#include "bedroom.h"
#include "../graphics.h"
#include "../palette.h"
#include <stddef.h>

#define VP_X 80
#define VP_Y 72

// draw a portion of a perspective line
static int draw_perspective_segment(int end_x, int end_y, int inner_x,
                                    ega_color color) {
  Point points[HEIGHT];

  size_t count =
      calculate_perspective_line(VP_X, VP_Y, end_x, end_y, points, HEIGHT);

  int inner_y = 0;

  for (size_t i = 0; i < count; i++) {
    Point point = points[i];

    // record the inner endpoint
    if (point.x == inner_x) {
      inner_y = point.y;
    }

    // draw only the requested portion of the line
    if (end_x < VP_X && point.x <= inner_x) {
      put_pixel(point.x, point.y, color);
    } else if (end_x > VP_X && point.x >= inner_x) {
      put_pixel(point.x, point.y, color);
    }
  }

  return inner_y;
}

// draw a perspective edge extending from a back wall corner
static void draw_perspective_edge(int corner_x, int corner_y) {
  int end_x = VP_X + (corner_x - VP_X) * 2;
  int end_y = VP_Y + (corner_y - VP_Y) * 2;

  draw_perspective_segment(end_x, end_y, corner_x, BLACK);
}

// draw the bedroom door on the right wall
static void draw_door(void) {
  // draw the top edge and retrieve its inner endpoint
  int left_top = draw_perspective_segment(144, 83, 128, BLACK);

  // draw the vertical edges
  draw_vertical_line(left_top, 110, 128, BLACK);
  draw_vertical_line(83, 123, 144, BLACK);

  // fill the door
  flood_fill(136, 98, DARK_GRAY, BROWN);

  // draw the door handle
  put_pixel(141, 105, YELLOW);
}

// draw the bedroom window on the left wall
static void draw_window(void) {
  // draw the top and bottom perspective edges
  int right_top = draw_perspective_segment(8, 84, 28, BLACK);
  int right_bottom = draw_perspective_segment(8, 116, 28, BLACK);

  // draw the vertical edges
  draw_vertical_line(84, 116, 8, BLACK);
  draw_vertical_line(right_top, right_bottom, 28, BLACK);

  // fill the window
  flood_fill(18, 95, DARK_GRAY, BLACK);

  // draw window dividers
  draw_vertical_line(82, 110, 18, BROWN);
  draw_perspective_segment(8, 100, 28, BROWN);
}

void draw_bedroom(void) {
  clear_frame_buffer(WHITE);

  // back wall
  draw_horizontal_line(40, 120, 50, BLACK);
  draw_horizontal_line(40, 120, 104, BLACK);
  draw_vertical_line(50, 104, 40, BLACK);
  draw_vertical_line(50, 104, 120, BLACK);

  // ceiling edges
  draw_perspective_edge(40, 50);
  draw_perspective_edge(120, 50);

  // floor edges
  draw_perspective_edge(40, 104);
  draw_perspective_edge(120, 104);

  // fill walls, floor, ceiling
  flood_fill(80, 15, WHITE, DARK_GRAY);
  flood_fill(15, 70, WHITE, DARK_GRAY);
  flood_fill(145, 70, WHITE, DARK_GRAY);
  flood_fill(80, 70, WHITE, LIGHT_GRAY);
  flood_fill(80, 145, WHITE, CYAN);

  // draw room objects
  draw_door();
  draw_window();
}
