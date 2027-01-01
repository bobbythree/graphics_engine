#ifndef PROMPT_H
#define PROMPT_H

#include "parser.h"
#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stddef.h>

#define PROMPT_HEIGHT 12
#define PROMPT_INPUT_SIZE COMMAND_INPUT_SIZE

typedef struct {
  char input[PROMPT_INPUT_SIZE];
  size_t length;
  SDL_Texture *texture;
} Prompt;

bool init_prompt(Prompt *prompt, SDL_Renderer *renderer);
void destroy_prompt(Prompt *prompt);
void clear_prompt(Prompt *prompt);
bool handle_prompt_event(Prompt *prompt, const SDL_Event *event);
void draw_prompt(const Prompt *prompt, SDL_Renderer *renderer,
                 const SDL_FRect *destination);

#endif
