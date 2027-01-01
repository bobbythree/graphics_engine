#include "graphics.h"
#include "palette.h"
#include "player.h"
#include "rooms/bedroom.h"
#include "sprite.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SCALE 4

// store original background picture
static uint8_t background_buffer[HEIGHT][WIDTH];

// store converted ARGB pixels for SDL rendering
static uint32_t render_buffer[HEIGHT][WIDTH];

static void convert_framebuffer(void) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      uint8_t color = framebuffer[y][x];
      render_buffer[y][x] = palette[color];
    }
  }
}

// main
int main(void) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    fprintf(stderr, "SDL error: %s\n", SDL_GetError());
    return 1;
  }

  // load walking sprite sheets
  Sprite walk_right;
  Sprite walk_front;
  Sprite walk_back;

  if (!load_sprite(&walk_right, "assets/punk_walk_right.png") ||
      !load_sprite(&walk_front, "assets/punk_walk_front.png") ||
      !load_sprite(&walk_back, "assets/punk_walk_back.png")) {
    SDL_Quit();
    return 1;
  }

  // create window
  SDL_Window *window =
      SDL_CreateWindow("AGI Graphics Engine", WIDTH * SCALE, HEIGHT * SCALE, 0);

  if (window == NULL) {
    fprintf(stderr, "Window error: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  // create renderer
  SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

  if (renderer == NULL) {
    fprintf(stderr, "Renderer error: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  // create texture
  SDL_Texture *texture =
      SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                        SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);

  if (texture == NULL) {
    fprintf(stderr, "Texture error: %s\n", SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  // draw background picture
  draw_bedroom();

  // initialize the bedroom collision map
  setup_bedroom_collision();

  // preserve original background
  memcpy(background_buffer, framebuffer, sizeof(background_buffer));

  SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

  // create instance of Player struct
  Player player = {.x = 40,
                   .y = 125,
                   .frame_index = 0,
                   .direction = DIRECTION_RIGHT,
                   .last_move_time = SDL_GetTicks(),
                   .last_frame_time = SDL_GetTicks()};

  // main loop
  bool running = true;
  SDL_Event event;
  while (running) {
    // process all pending events
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
    }

    // get the current keyboard state
    const bool *keys = SDL_GetKeyboardState(NULL);

    // determine movement direction
    int dx = 0;

    if (keys[SDL_SCANCODE_LEFT]) {
      dx--;
    }

    if (keys[SDL_SCANCODE_RIGHT]) {
      dx++;
    }

    int dy = 0;

    if (keys[SDL_SCANCODE_UP]) {
      dy--;
    }

    if (keys[SDL_SCANCODE_DOWN]) {
      dy++;
    }

    // update player state
    update_player(&player, dx, dy, SDL_GetTicks());

    // restore the original background
    memcpy(framebuffer, background_buffer, sizeof(background_buffer));

    // select the walking sprite sheet
    const Sprite *walk = &walk_right;

    if (player.direction == DIRECTION_UP) {
      walk = &walk_back;
    } else if (player.direction == DIRECTION_DOWN) {
      walk = &walk_front;
    }

    // draw the character
    draw_sprite(walk, player.x, player.y, player.frame_index,
                player.direction == DIRECTION_LEFT);

    // convert palette indices to ARGB values
    convert_framebuffer();

    // upload the completed frame
    SDL_UpdateTexture(texture, NULL, render_buffer, WIDTH * sizeof(uint32_t));

    // render
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  // tear down
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);

  SDL_Quit();

  return 0;
}
