#include "game_objects.h"
#include <stddef.h>
#include <string.h>

static game_object_t game_objects[] = {
    {.id = "bedroom_door",
     .name = "door",
     .is_openable = true,
     .closed_description = "your bedroom door.",
     .open_description = "Looking out your door you see a small landing that "
                         "leads to a downward staircase.",
     .parent_id = "bedroom"},

    {.id = "bedroom_bed",
     .name = "bed",
     .description = "Your bed",
     .parent_id = "bedroom"},
    {.id = "bedroom_desk",
     .name = "desk",
     .description = "An old wooden desk with one drawer.",
     .is_container = true,
     .parent_id = "bedroom"},

    {.id = "bedroom_drawer",
     .name = "drawer",
     .closed_description = "I don't know dude, it's a drawer.",
     .open_description = "The drawer is now open.",
     .is_openable = true,
     .is_container = true,
     .parent_id = "bedroom_desk"},

    {.id = "bedroom_computer",
     .name = "computer",
     .parent_id = "bedroom_desk",
     .description = "Your trusty computer sits atop your desk."},

    {.id = "thumbdrive",
     .name = "thumbdrive",
     .description = "A really old thumbdrive. Not a model that you recognize.",
     .parent_id = "bedroom_drawer",
     .is_portable = true},

    {.id = "bedroom_window",
     .name = "window",
     .is_openable = true,
     .closed_description = "The window is very dirty and difficult to see "
                           "through. All you see is "
                           "the indication of artificial light outside.",
     .open_description =
         "Looking out the open window you can see many video screens up on "
         "tall poles that are broadcasting ads for various corporate "
         "interests such as: Pear, MacroFirm and Moser",
     .parent_id = "bedroom"},

};

// helper func for finding game objects by id
game_object_t *find_object_by_id(const char *id) {
  size_t object_count = sizeof(game_objects) / sizeof(game_objects[0]);

  for (size_t i = 0; i < object_count; i++) {
    if (strcmp(game_objects[i].id, id) == 0) {
      return &game_objects[i];
    }
  }

  return NULL;
}
