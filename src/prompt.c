#include "prompt.h"
#include "font.h"
#include "palette.h"
#include <string.h>

#define VISIBLE_CHARACTERS ((TEXT_BUFFER_WIDTH / FONT_WIDTH) - 3)

// store the indexed pixels of the command prompt
static uint8_t prompt_buffer[PROMPT_HEIGHT][TEXT_BUFFER_WIDTH];

// store converted ARGB pixels for SDL rendering
static uint32_t prompt_render_buffer[PROMPT_HEIGHT][TEXT_BUFFER_WIDTH];

// initialize the command prompt and its texture
bool init_prompt(Prompt *prompt, SDL_Renderer *renderer) {
  *prompt = (Prompt){0};

  prompt->texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                      SDL_TEXTUREACCESS_STREAMING,
                                      TEXT_BUFFER_WIDTH, PROMPT_HEIGHT);

  if (prompt->texture == NULL) {
    return false;
  }

  SDL_SetTextureScaleMode(prompt->texture, SDL_SCALEMODE_NEAREST);

  return true;
}

// release the command prompt texture
void destroy_prompt(Prompt *prompt) { SDL_DestroyTexture(prompt->texture); }

// clear the current command
void clear_prompt(Prompt *prompt) {
  prompt->length = 0;
  prompt->input[0] = '\0';
}

// process keyboard events related to the command prompt
bool handle_prompt_event(Prompt *prompt, const SDL_Event *event) {
  if (event->type == SDL_EVENT_TEXT_INPUT) {
    const char *text = event->text.text;

    // append printable ASCII characters to the input buffer
    while (*text != '\0') {
      unsigned char character = (unsigned char)*text;

      if (character >= 32 && character <= 126 &&
          prompt->length < PROMPT_INPUT_SIZE - 1) {
        prompt->input[prompt->length] = (char)character;
        prompt->length++;
        prompt->input[prompt->length] = '\0';
      }

      text++;
    }
  } else if (event->type == SDL_EVENT_KEY_DOWN) {
    // remove the last character when backspace is pressed
    if (event->key.key == SDLK_BACKSPACE && prompt->length > 0) {
      prompt->length--;
      prompt->input[prompt->length] = '\0';
    }

    // signal that the player submitted a command
    if (event->key.key == SDLK_RETURN || event->key.key == SDLK_KP_ENTER) {
      return prompt->length > 0 && !event->key.repeat;
    }
  }

  return false;
}

// render the command prompt
void draw_prompt(const Prompt *prompt, SDL_Renderer *renderer,
                 const SDL_FRect *destination) {
  // clear the prompt background
  memset(prompt_buffer, BLACK, sizeof(prompt_buffer));

  // determine which portion of the command is visible
  size_t start = 0;

  if (prompt->length > VISIBLE_CHARACTERS) {
    start = prompt->length - VISIBLE_CHARACTERS;
  }

  // draw the command prefix
  draw_text(prompt_buffer, PROMPT_HEIGHT, 0, 2, "> ", WHITE);

  // draw the visible portion of the player's input
  draw_text(prompt_buffer, PROMPT_HEIGHT, 16, 2, prompt->input + start, WHITE);

  // draw the cursor immediately after the input
  int cursor_x = 16 + (int)(prompt->length - start) * FONT_WIDTH;

  draw_character(prompt_buffer, PROMPT_HEIGHT, cursor_x, 2, '_', WHITE);

  // convert palette indices to ARGB values
  for (int y = 0; y < PROMPT_HEIGHT; y++) {
    for (int x = 0; x < TEXT_BUFFER_WIDTH; x++) {
      prompt_render_buffer[y][x] = palette[prompt_buffer[y][x]];
    }
  }

  // upload the prompt pixels to its texture
  SDL_UpdateTexture(prompt->texture, NULL, prompt_render_buffer,
                    TEXT_BUFFER_WIDTH * sizeof(uint32_t));

  // render the prompt underneath the game picture
  SDL_RenderTexture(renderer, prompt->texture, NULL, destination);
}
