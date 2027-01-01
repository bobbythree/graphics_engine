#ifndef COLLISION_H
#define COLLISION_H

#include <stdbool.h>

void reset_collision_map(void);
void set_walkable(int x, int y, bool walkable);
bool is_walkable(int x, int y);

#endif
