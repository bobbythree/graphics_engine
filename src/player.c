#include "player.h"
#include "collision.h"
#include "sprite.h"

#define MOVE_INTERVAL 30
#define ANIMATION_INTERVAL 120
#define FOOTPRINT_WIDTH SPRITE_WIDTH

// check whether the player's feet can occupy a proposed position
static bool can_move_to(int x, int y) {
  // calculate the centered horizontal collision footprint
  int foot_left = x + (SPRITE_WIDTH - FOOTPRINT_WIDTH) / 2;
  int foot_y = y + SPRITE_HEIGHT - 1;

  // check every position across the collision footprint
  for (int i = 0; i < FOOTPRINT_WIDTH; i++) {
    if (!is_walkable(foot_left + i, foot_y)) {
      return false;
    }
  }

  return true;
}

// update player movement, direction, and animation
void update_player(Player *player, int dx, int dy, uint64_t current_time) {
  // give horizontal movement priority
  if (dx != 0) {
    dy = 0;
  }

  // update facing direction
  if (dx < 0) {
    player->direction = DIRECTION_LEFT;
  } else if (dx > 0) {
    player->direction = DIRECTION_RIGHT;
  } else if (dy < 0) {
    player->direction = DIRECTION_UP;
  } else if (dy > 0) {
    player->direction = DIRECTION_DOWN;
  }

  if (dx == 0 && dy == 0) {
    // reset timers while stationary
    player->last_move_time = current_time;
    player->last_frame_time = current_time;
  } else {
    // update position
    while (current_time - player->last_move_time >= MOVE_INTERVAL) {
      // calculate the proposed player position
      int next_x = player->x + dx;
      int next_y = player->y + dy;

      // move only if the proposed position is walkable
      if (can_move_to(next_x, next_y)) {
        player->x = next_x;
        player->y = next_y;
      }

      // advance the movement timer even if movement was blocked
      player->last_move_time += MOVE_INTERVAL;
    }

    // update animation
    while (current_time - player->last_frame_time >= ANIMATION_INTERVAL) {
      player->frame_index = (player->frame_index + 1) % FRAME_COUNT;
      player->last_frame_time += ANIMATION_INTERVAL;
    }
  }
}
