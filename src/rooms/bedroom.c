#include "bedroom.h"
#include "../collision.h"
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

// window
static void draw_window(void) {
  Point points[HEIGHT];

  // draw the perspective edges of the wooden frame
  int right_top = draw_perspective_segment(8, 84, 28, BROWN);
  int right_bottom = draw_perspective_segment(8, 116, 28, BROWN);

  // draw the vertical edges of the wooden frame
  draw_vertical_line(84, 116, 8, BROWN);
  draw_vertical_line(right_top, right_bottom, 28, BROWN);

  // fill the window with the night sky
  flood_fill(18, 95, DARK_GRAY, BLACK);

  // calculate the lower window edge to constrain the buildings
  size_t count = calculate_perspective_line(VP_X, VP_Y, 8, 116, points, HEIGHT);

  // draw the city skyline using vertical lines
  for (size_t i = 0; i < count; i++) {
    Point point = points[i];

    if (point.x < 10 || point.x > 26) {
      continue;
    }

    // determine the height of each building
    int building_top;

    if (point.x <= 14) {
      building_top = 94;
    } else if (point.x >= 16 && point.x <= 20) {
      building_top = 88;
    } else if (point.x >= 22) {
      building_top = 96;
    } else {
      continue;
    }

    // keep the buildings inside the window frame
    int building_bottom = point.y - 2;

    // color the building
    draw_vertical_line(building_top, building_bottom, point.x, DARK_GRAY);

    // draw illuminated and unilluminated building windows
    if (point.x % 2 != 0) {
      for (int y = building_top + 2; y < building_bottom; y += 3) {
        ega_color color = (point.x + y / 3) % 3 == 0 ? BLACK : WHITE;

        put_pixel(point.x, y, color);
      }
    }
  }

  // draw the window dividers over the cityscape
  draw_vertical_line(82, 110, 18, BROWN);
  draw_perspective_segment(8, 100, 28, BROWN);
}

// bed
// draw the bedroom bed
static void draw_bed(void) {
  Point points[HEIGHT];

  // color the rectangular portion of the mattress
  for (int y = 129; y < 134; y++) {
    draw_horizontal_line(0, 35, y, LIGHT_GRAY);
  }

  // draw the vertical mattress edge
  draw_vertical_line(129, 134, 35, BLACK);

  // calculate the lower perspective edge of the mattress
  size_t count =
      calculate_perspective_line(VP_X, VP_Y, 11, 167, points, HEIGHT);

  for (size_t i = 0; i < count; i++) {
    Point point = points[i];

    if (point.y >= 134) {
      // color the mattress side
      draw_horizontal_line(0, point.x, point.y, LIGHT_GRAY);

      // draw the lower edge of the mattress
      put_pixel(point.x, point.y, BLACK);
    }
  }

  // calculate the upper perspective edge of the mattress
  count = calculate_perspective_line(VP_X, VP_Y, 5, 167, points, HEIGHT);

  for (size_t i = 0; i < count; i++) {
    Point point = points[i];

    if (point.y >= 129) {
      // color the red blanket
      draw_horizontal_line(0, point.x, point.y, RED);

      // draw the upper edge of the mattress
      put_pixel(point.x, point.y, BLACK);
    }
  }

  // draw the horizontal edge at the head of the bed
  draw_horizontal_line(0, 35, 129, BLACK);

  // draw the pillow's thickness and upper surface
  for (int y = 132; y <= 141; y++) {
    int right_x = 26 - (y - 132);

    // round the rear and front corners
    if (y == 132 || y == 141) {
      right_x -= 2;
    }

    // color the gray base below the upper surface
    draw_horizontal_line(0, right_x, y + 2, LIGHT_GRAY);

    // color the white upper surface
    draw_horizontal_line(0, right_x, y, WHITE);
  }
}

// desk
static void draw_desk(void) {
  // color both legs using horizontal lines
  for (int y = 102; y <= 110; y++) {
    draw_horizontal_line(56, 59, y, BROWN);
    draw_horizontal_line(101, 104, y, BROWN);
  }

  // outline the left leg
  draw_vertical_line(102, 110, 56, BLACK);
  draw_vertical_line(102, 110, 59, BLACK);
  draw_horizontal_line(56, 59, 110, BLACK);

  // outline the right leg
  draw_vertical_line(102, 110, 101, BLACK);
  draw_vertical_line(102, 110, 104, BLACK);
  draw_horizontal_line(101, 104, 110, BLACK);

  // color the front panel using horizontal lines
  for (int y = 96; y <= 102; y++) {
    draw_horizontal_line(56, 104, y, BROWN);
  }

  // outline the front panel
  draw_horizontal_line(56, 104, 96, BLACK);
  draw_horizontal_line(56, 104, 102, BLACK);
  draw_vertical_line(96, 102, 56, BLACK);
  draw_vertical_line(96, 102, 104, BLACK);

  // color the desktop, widening each row toward the foreground
  for (int y = 92; y <= 96; y++) {
    int offset = y - 92;

    draw_horizontal_line(60 - offset, 100 + offset, y, BROWN);
  }

  // draw the perspective edges of the desktop
  draw_perspective_segment(56, 96, 60, BLACK);
  draw_perspective_segment(104, 96, 100, BLACK);

  // draw the rear and front edges of the desktop
  draw_horizontal_line(60, 100, 92, BLACK);
  draw_horizontal_line(56, 104, 96, BLACK);

  // draw the drawer outline
  draw_horizontal_line(68, 92, 98, BLACK);
  draw_horizontal_line(68, 92, 101, BLACK);
  draw_vertical_line(98, 101, 68, BLACK);
  draw_vertical_line(98, 101, 92, BLACK);

  // draw the drawer handle
  draw_horizontal_line(78, 82, 99, BLACK);
}

// computer and monitor
static void draw_computer(void) {
  // draw the computer tower
  for (int y = 82; y <= 94; y++) {
    draw_horizontal_line(62, 70, y, BLACK);
  }

  // shade the right side of the tower
  draw_vertical_line(83, 94, 70, DARK_GRAY);

  // draw the disk drive and power indicator
  draw_horizontal_line(64, 67, 84, LIGHT_GRAY);
  put_pixel(64, 91, LIGHT_GREEN);

  // draw the monitor stand
  for (int x = 83; x <= 87; x++) {
    draw_vertical_line(91, 94, x, BLACK);
  }

  // draw the base of the monitor stand
  draw_horizontal_line(80, 90, 94, BLACK);

  // draw the monitor housing
  for (int y = 79; y <= 91; y++) {
    draw_horizontal_line(73, 97, y, BLACK);
  }

  // color the monitor bezel
  for (int y = 80; y <= 90; y++) {
    draw_horizontal_line(74, 96, y, DARK_GRAY);
  }

  // color the screen
  for (int y = 81; y <= 89; y++) {
    draw_horizontal_line(76, 94, y, BLACK);
  }

  // draw green lines of code on the screen
  draw_horizontal_line(78, 89, 82, LIGHT_GREEN);
  draw_horizontal_line(80, 85, 84, LIGHT_GREEN);
  draw_horizontal_line(87, 92, 84, LIGHT_GREEN);
  draw_horizontal_line(80, 90, 86, LIGHT_GREEN);
  draw_horizontal_line(78, 84, 88, LIGHT_GREEN);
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
  draw_desk();
  draw_computer();
  draw_bed();
}

// define the walkable areas of the bedroom
void setup_bedroom_collision(void) {
  Point points[HEIGHT];

  // start with the entire room blocked
  reset_collision_map();

  // mark the area below the back wall as walkable
  for (int y = 105; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      set_walkable(x, y, true);
    }
  }

  // calculate the left wall-floor boundary
  size_t count = calculate_perspective_line(VP_X, VP_Y, 0, 136, points, HEIGHT);

  // block positions on the left wall
  for (size_t i = 0; i < count; i++) {
    Point point = points[i];

    if (point.y > 104) {
      for (int x = 0; x <= point.x; x++) {
        set_walkable(x, point.y, false);
      }
    }
  }

  // calculate the right wall-floor boundary
  count = calculate_perspective_line(VP_X, VP_Y, 160, 136, points, HEIGHT);

  // block positions on the right wall
  for (size_t i = 0; i < count; i++) {
    Point point = points[i];

    if (point.y > 104) {
      for (int x = point.x; x < WIDTH; x++) {
        set_walkable(x, point.y, false);
      }
    }
  }

  // block the floor occupied by the desk
  for (int y = 105; y <= 110; y++) {
    int offset = (y - 104) * 4 / 6;

    for (int x = 60 - offset; x <= 100 + offset; x++) {
      set_walkable(x, y, false);
    }
  }

  // prevent the player from stepping onto the head of the bed
  for (int y = 129; y < 134; y++) {
    for (int x = 0; x <= 35; x++) {
      set_walkable(x, y, false);
    }
  }

  // calculate the lower perspective edge of the bed
  count = calculate_perspective_line(VP_X, VP_Y, 11, 167, points, HEIGHT);

  // block the floor occupied by the bed
  for (size_t i = 0; i < count; i++) {
    Point point = points[i];

    if (point.y >= 134) {
      for (int x = 0; x <= point.x; x++) {
        set_walkable(x, point.y, false);
      }
    }
  }
}
