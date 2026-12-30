#include "graphics.h"
#include "palette.h"
#include "picture.h"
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

// store orig background picture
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

  // preserve orig background
  memcpy(background_buffer, framebuffer, sizeof(background_buffer));

  SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

  // track current animation frame
  int frame_index = 0;

  // record last animation update time
  uint64_t last_frame_time = SDL_GetTicks();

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

    // get current time
    uint64_t current_time = SDL_GetTicks();

    // advance animation every 120ms
    if (current_time - last_frame_time >= 120) {
      frame_index = (frame_index + 1) % FRAME_COUNT;
      last_frame_time = current_time;
    }

    // restore the original background
    memcpy(framebuffer, background_buffer, sizeof(background_buffer));

    // draw the character
    draw_sprite(25, 125, frame_index);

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
