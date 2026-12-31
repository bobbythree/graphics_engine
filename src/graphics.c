#include "graphics.h"
#include "palette.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

// stores palette index of every pixel
uint8_t framebuffer[HEIGHT][WIDTH];

// draw a single pixel at the given coordinates
void put_pixel(int x, int y, ega_color color) {
  // ignore coordinates outside the framebuffer
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  // ignore invalid palette colors
  if (color < 0 || color >= COLOR_COUNT) {
    return;
  }

  framebuffer[y][x] = color;
}

// fill the entire framebuffer with one color
void clear_frame_buffer(ega_color color) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      put_pixel(x, y, color);
    }
  }
}

// draw a horizontal line at a fixed y coordinate
void draw_horizontal_line(int x1, int x2, int y, ega_color color) {
  // swap endpoints if x1 is greater than x2
  if (x1 > x2) {
    int temp = x1;
    x1 = x2;
    x2 = temp;
  }

  for (int x = x1; x <= x2; x++) {
    put_pixel(x, y, color);
  }
}

// draw a vertical line at a fixed x coordinate
void draw_vertical_line(int y1, int y2, int x, ega_color color) {
  // swap endpoints if y1 is greater than y2
  if (y1 > y2) {
    int temp = y1;
    y1 = y2;
    y2 = temp;
  }

  for (int y = y1; y <= y2; y++) {
    put_pixel(x, y, color);
  }
}

// draw a 45-degree diagonal line from left to right
void draw_diagonal_line(int x1, int y1, int x2, int y2, ega_color color) {

  // move up or down depending on the endpoint
  int y_step;
  if (y1 > y2) {
    y_step = -1;
  } else {
    y_step = 1;
  }

  // move one pixel horizontally and vertically each iteration
  for (int x = x1, y = y1; x <= x2; x++, y += y_step) {
    put_pixel(x, y, color);
  }
}

// draw a line using Bresenham's algorithm
void draw_line(int x1, int y1, int x2, int y2, ega_color color) {
  // determine whether to move up or down
  int y_step;
  if (y1 > y2) {
    y_step = -1;
  } else {
    y_step = 1;
  }

  // determine whether to move left or right
  int x_step;
  if (x1 > x2) {
    x_step = -1;
  } else {
    x_step = 1;
  }

  // calculate the total distance to travel along each axis
  int dx = abs(x2 - x1);
  int dy = abs(y2 - y1);

  // initialize the error using the difference between axis distances
  int error_acc = (dx - dy);

  // start drawing at the first endpoint
  int x = x1;
  int y = y1;

  while (true) {
    put_pixel(x, y, color);

    // exit after drawing the final pixel
    if (x == x2 && y == y2) {
      break;
    }

    // double the error to avoid fractional stepping thresholds
    int e2 = 2 * error_acc;

    // move horizontally if the error is above the horizontal threshold
    if (e2 > -dy) {
      error_acc -= dy;
      x += x_step;
    }

    // move vertically if the error is below the vertical threshold
    if (e2 < dx) {
      error_acc += dx;
      y += y_step;
    }
  }
}

// calculate and store the pixel coordinates of a perspective line
size_t calculate_perspective_line(int vp_x, int vp_y, int end_x, int end_y,
                                  Point *points, size_t capacity) {
  int x_step = vp_x > end_x ? -1 : 1;
  int y_step = vp_y > end_y ? -1 : 1;

  int dx = abs(end_x - vp_x);
  int dy = abs(end_y - vp_y);

  int error_acc = dx - dy;

  // start at the vanishing point
  int x = vp_x;
  int y = vp_y;

  size_t count = 0;

  while (true) {
    // prevent writing beyond the array
    if (count >= capacity) {
      return 0;
    }

    // store the current pixel coordinates
    points[count].x = x;
    points[count].y = y;
    count++;

    // exit after reaching the final endpoint
    if (x == end_x && y == end_y) {
      break;
    }

    int e2 = 2 * error_acc;

    if (e2 > -dy) {
      error_acc -= dy;
      x += x_step;
    }

    if (e2 < dx) {
      error_acc += dx;
      y += y_step;
    }
  }

  return count;
}

// flood fill
void flood_fill(int x, int y, ega_color old_color, ega_color new_color) {
  // ignore coordinates outside the framebuffer
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  // ignore invalid palette colors
  if (old_color < 0 || old_color >= COLOR_COUNT || new_color < 0 ||
      new_color >= COLOR_COUNT) {
    return;
  }

  // nothing to change if both colors are identical
  if (old_color == new_color) {
    return;
  }

  // ignore starting pixels that do not match the old color
  if (framebuffer[y][x] != old_color) {
    return;
  }

  // allocate enough space to store every pixel's coordinates
  Point stack[WIDTH * HEIGHT];

  // number of points waiting to be processed
  int stack_size = 0;

  // add the starting coordinates to the stack
  stack[stack_size].x = x;
  stack[stack_size].y = y;
  stack_size++;

  // recolor the starting pixel to prevent it from being added again
  put_pixel(x, y, new_color);

  // continue until all discovered points have been processed
  while (stack_size > 0) {
    // remove the last point added to the stack
    stack_size--;
    Point current = stack[stack_size];

    // calculate the coordinates of the four adjacent pixels
    Point neighbors[4] = {{current.x - 1, current.y},
                          {current.x + 1, current.y},
                          {current.x, current.y - 1},
                          {current.x, current.y + 1}};

    // examine each neighboring pixel
    for (size_t i = 0; i < sizeof(neighbors) / sizeof(neighbors[0]); i++) {
      Point neighbor = neighbors[i];

      // skip neighbors outside the framebuffer
      if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 ||
          neighbor.y >= HEIGHT) {
        continue;
      }

      // skip boundaries and pixels that have already been recolored
      if (framebuffer[neighbor.y][neighbor.x] != old_color) {
        continue;
      }

      // recolor the neighbor so it cannot be added to the stack twice
      put_pixel(neighbor.x, neighbor.y, new_color);

      // add the neighbor so its neighbors can be examined later
      stack[stack_size] = neighbor;
      stack_size++;
    }
  }
}
