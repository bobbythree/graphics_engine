#include "sprite.h"
#include "graphics.h"
#include "palette.h"
#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define SPRITE_WIDTH 12
#define SPRITE_HEIGHT 24
#define SHEET_WIDTH (SPRITE_WIDTH * FRAME_COUNT)

// store the indexed pixels of the sprite sheet
static uint8_t sprite_pixels[SPRITE_HEIGHT][SHEET_WIDTH];

// find palette index of an ARGB pixel
static int find_palette_index(uint32_t pixel) {
  // identify transparent pixels
  if ((pixel >> 24) == 0) {
    return COLOR_COUNT;
  }

  // search the EGA palette
  for (int i = 0; i < COLOR_COUNT; i++) {
    if (palette[i] == pixel) {
      return i;
    }
  }

  // pixel does not match the palette
  return -1;
}

bool load_sprite(const char *path) {
  SDL_Surface *surface = SDL_LoadPNG(path);

  if (surface == NULL) {
    fprintf(stderr, "sprite error: %s\n", SDL_GetError());
    return false;
  }

  printf("sprite loaded: %d x %d\n", surface->w, surface->h);

  // convert the surface to ARGB8888
  SDL_Surface *converted =
      SDL_ConvertSurface(surface, SDL_PIXELFORMAT_ARGB8888);

  // free the original surface
  SDL_DestroySurface(surface);

  // check whether conversion succeeded
  if (converted == NULL) {
    fprintf(stderr, "Conversion error: %s\n", SDL_GetError());
    return false;
  }

  // validate sprite sheet dimensions
  if (converted->w != SHEET_WIDTH || converted->h != SPRITE_HEIGHT) {
    fprintf(stderr, "Invalid sprite sheet dimensions\n");
    SDL_DestroySurface(converted);
    return false;
  }

  if (!SDL_LockSurface(converted)) {
    fprintf(stderr, "Surface error: %s\n", SDL_GetError());
    SDL_DestroySurface(converted);
    return false;
  }

  // convert every pixel to an EGA palette index
  for (int y = 0; y < converted->h; y++) {
    const uint8_t *row =
        (const uint8_t *)converted->pixels + y * converted->pitch;

    const uint32_t *pixels = (const uint32_t *)row;

    for (int x = 0; x < converted->w; x++) {
      int index = find_palette_index(pixels[x]);

      // reject colors outside the EGA palette
      if (index == -1) {
        fprintf(stderr, "Invalid sprite color at %d, %d\n", x, y);
        SDL_UnlockSurface(converted);
        SDL_DestroySurface(converted);
        return false;
      }

      sprite_pixels[y][x] = (uint8_t)index;
    }
  }

  SDL_UnlockSurface(converted);

  // free the converted surface
  SDL_DestroySurface(converted);

  return true;
}

// draw one frame of the sprite sheet
void draw_sprite(int x, int y, int frame_index, bool flip_x) {
  if (frame_index < 0 || frame_index >= FRAME_COUNT) {
    return;
  }

  // calculate the starting column of the frame
  int frame_x = frame_index * SPRITE_WIDTH;

  for (int sy = 0; sy < SPRITE_HEIGHT; sy++) {
    for (int sx = 0; sx < SPRITE_WIDTH; sx++) {
      // determine the source pixel's horizontal position
      int source_x = sx;

      if (flip_x) {
        source_x = SPRITE_WIDTH - 1 - sx;
      }

      uint8_t color = sprite_pixels[sy][frame_x + source_x];

      // skip transparent pixels
      if (color == COLOR_COUNT) {
        continue;
      }

      put_pixel(x + sx, y + sy, (ega_color)color);
    }
  }
}
