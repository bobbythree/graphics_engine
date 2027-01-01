#include "collision.h"
#include "graphics.h"

// store whether each position in the room is walkable
static bool collision_map[HEIGHT][WIDTH];

// mark every position as blocked
void reset_collision_map(void) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      collision_map[y][x] = false;
    }
  }
}

// set whether a position is walkable
void set_walkable(int x, int y, bool walkable) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  collision_map[y][x] = walkable;
}

// check whether a position is walkable
bool is_walkable(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return false;
  }

  return collision_map[y][x];
}
