#include "graphics.h"
#include "palette.h"
#include "picture.h"
#include "player.h"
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
#define MOVE_INTERVAL 30
#define ANIMATION_INTERVAL 120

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

  // load sprite
  if (!load_sprite("assets/punk_walk_right_v2.png")) {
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
  draw_picture();

  // preserve original background
  memcpy(background_buffer, framebuffer, sizeof(background_buffer));

  SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

  // create instance of Player struct
  Player player = {.x = 25,
                   .y = 125,
                   .frame_index = 0,
                   .facing_left = false,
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

    // determine horizontal movement direction
    int dx = 0;

    if (keys[SDL_SCANCODE_LEFT]) {
      dx--;
    }

    if (keys[SDL_SCANCODE_RIGHT]) {
      dx++;
    }

    // update the facing direction when moving
    if (dx < 0) {
      player.facing_left = true;
    } else if (dx > 0) {
      player.facing_left = false;
    }

    // get current time
    uint64_t current_time = SDL_GetTicks();

    // move character
    if (dx == 0) {
      // reset timers while the character is stationary
      player.last_move_time = current_time;
      player.last_frame_time = current_time;
    } else {
      // move at a fixed time interval
      while (current_time - player.last_move_time >= MOVE_INTERVAL) {
        player.x += dx;
        player.last_move_time += MOVE_INTERVAL;
      }

      // advance the animation at a fixed time interval
      while (current_time - player.last_frame_time >= ANIMATION_INTERVAL) {
        player.frame_index = (player.frame_index + 1) % FRAME_COUNT;
        player.last_frame_time += ANIMATION_INTERVAL;
      }
    }

    // restore the original background
    memcpy(framebuffer, background_buffer, sizeof(background_buffer));

    // draw the character
    draw_sprite(player.x, player.y, player.frame_index, player.facing_left);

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
