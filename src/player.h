#ifndef PLAYER_H
#define PLAYER_H

#include <stdint.h>

typedef enum {
  DIRECTION_RIGHT,
  DIRECTION_LEFT,
  DIRECTION_UP,
  DIRECTION_DOWN
} Direction;

// store character state
typedef struct {
  int x;
  int y;
  int frame_index;
  Direction direction;
  uint64_t last_move_time;
  uint64_t last_frame_time;
} Player;

void update_player(Player *player, int dx, int dy, uint64_t current_time);

#endif
