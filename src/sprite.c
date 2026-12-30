#include "sprite.h"
#include "palette.h"
#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdio.h>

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

  if (!SDL_LockSurface(converted)) {
    fprintf(stderr, "Surface error: %s\n", SDL_GetError());
    SDL_DestroySurface(converted);
    return false;
  }

  int x = 4;
  int y = 1;

  // locate the beginning of the row
  const uint8_t *row =
      (const uint8_t *)converted->pixels + y * converted->pitch;

  // interpret the row as 32-bit pixels
  const uint32_t *pixels = (const uint32_t *)row;

  // retrieve the pixel
  uint32_t pixel = pixels[x];

  printf("Pixel: 0x%08X\n", (unsigned int)pixel);

  // find the EGA palette index matching the pixel color
  int index = find_palette_index(pixel);
  printf("Palette index: %d\n", index);

  SDL_UnlockSurface(converted);

  // free the converted surface
  SDL_DestroySurface(converted);

  return true;
}
