#include "sprite.h"
#include <SDL3/SDL.h>
#include <stdio.h>

bool load_sprite(const char *path) {
  SDL_Surface *surface = SDL_LoadPNG(path);

  if (surface == NULL) {
    fprintf(stderr, "sprite error: %s\n", SDL_GetError());
    return false;
  }

  printf("sprite loaded: %d x %d\n", surface->w, surface->h);

  SDL_DestroySurface(surface);

  return true;
}
