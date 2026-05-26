#ifndef FARMS_RACE_BOARD_H
#define FARMS_RACE_BOARD_H

#include <SDL3/SDL.h>

// Hex constants
#define HEX_VERT_LEN 6
#define HEX_IND_LEN 12
#define HEX_SIDE_LENGTH 100.0

typedef enum Resource {
  WOOD,
  BRICK,
  WHEAT,
  WEAPONS,
  PLUTONIUM
} Resource;

// Hex struct
typedef struct Hex {
  SDL_Point offset;
  SDL_Vertex vert[HEX_VERT_LEN];
  int indices[HEX_IND_LEN];
  Resource type;

  Hex(SDL_Point p) : offset(p) {}
} Hex;

// Render hex tile 
bool drawHex(SDL_Renderer *renderer, SDL_Texture *texture, Hex *hex, Resource type = WHEAT) {
  // Calculate hex vertices
  for (int i = 0; i < HEX_VERT_LEN; i++) {
    float angle = SDL_PI_F / 3 * i + SDL_PI_F / 2;

    hex->vert[i].position.x = hex->offset.x + HEX_SIDE_LENGTH * SDL_cosf(angle);
    hex->vert[i].position.y = hex->offset.y + HEX_SIDE_LENGTH * SDL_sinf(angle);

    hex->vert[i].color.r = 1.0;
    hex->vert[i].color.g = 1.0;
    hex->vert[i].color.b = 1.0;
    hex->vert[i].color.a = 1.0;

    hex->vert[i].tex_coord.x = 0.5 + 0.5 * SDL_cosf(angle);
    hex->vert[i].tex_coord.y = 0.5 + 0.5 * SDL_sinf(angle);
  }

  // Calculate hex indices
  int idx = 0;
  for (int i = 1; i < HEX_VERT_LEN - 1; i++) {
    hex->indices[idx++] = 0;
    hex->indices[idx++] = i;
    hex->indices[idx++] = i + 1;
  }

  // Render hex and return status
  return SDL_RenderGeometry(renderer, texture, hex->vert, HEX_VERT_LEN, hex->indices, HEX_IND_LEN);
}

#endif
