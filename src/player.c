#include "player.h"
#include "sprite.h"

#define MOVE_INTERVAL 30
#define ANIMATION_INTERVAL 120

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
      player->x += dx;
      player->y += dy;
      player->last_move_time += MOVE_INTERVAL;
    }

    // update animation
    while (current_time - player->last_frame_time >= ANIMATION_INTERVAL) {
      player->frame_index = (player->frame_index + 1) % FRAME_COUNT;
      player->last_frame_time += ANIMATION_INTERVAL;
    }
  }
}
