#include <stdbool.h>

#ifndef GAME_OBJECTS_H
#define GAME_OBJECTS_H

typedef struct {
  const char *id;
  const char *name;
  const char *description;
  const char *open_description;
  const char *closed_description;
  const char *parent_id;
  bool is_portable;
  bool is_container;
  bool is_openable;
  bool is_open;
  bool is_lockable;
  bool is_locked;
  bool is_talkable;
} game_object_t;

game_object_t *find_object_by_id(const char *id);

#endif
