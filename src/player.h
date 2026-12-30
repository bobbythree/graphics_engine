#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <stdint.h>

// store character state
typedef struct {
  int x;
  int y;
  int frame_index;
  bool facing_left;
  uint64_t last_move_time;
  uint64_t last_frame_time;
} Player;

void update_player(Player *player, int dx, uint64_t current_time);

#endif
