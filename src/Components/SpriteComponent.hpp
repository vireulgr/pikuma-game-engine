#ifndef __SPRITE_COMPONENT_HPP__
#define __SPRITE_COMPONENT_HPP__
#include <string>
#include "SDL_rect.h"

struct SpriteComponent {
  std::string assetId;
  SDL_Rect spriteMapLocation;
  SpriteComponent() = default;
  SpriteComponent(std::string const & assetId, int width, int height, int mapLocX = 0, int mapLocY = 0)
    : assetId(assetId)
  {
    spriteMapLocation.x = mapLocX;
    spriteMapLocation.y = mapLocY;
    spriteMapLocation.w = width;
    spriteMapLocation.h = height;
  }
};

#endif
