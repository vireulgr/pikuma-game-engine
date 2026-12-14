#ifndef __RENDERING_SYSTEM_H__
#define __RENDERING_SYSTEM_H__
#include "../ECS/ECS.hpp"
#include "../Components/SpriteComponent.hpp"
#include "../Components/TransformComponent.hpp"
#include "SDL_rect.h"
#include "SDL_render.h"

#include "../AssetStore/AssetStore.hpp"

class RenderSystem : public System {
  SDL_Renderer * renderer = nullptr;
  public:
    RenderSystem(SDL_Renderer * _renderer) 
      : System() 
      , renderer(_renderer)
    {
      RequireComponent<SpriteComponent>();
      RequireComponent<TransformComponent>();
    }

    void render(std::unique_ptr<AssetStore> & assetStore) {
      for (auto entity: GetSystemEntities()) {
        TransformComponent& transform = entity.getComponent<TransformComponent>();
        SpriteComponent& sprite = entity.getComponent<SpriteComponent>();
        SDL_Rect destinationRect;
        destinationRect.x = static_cast<int>(transform.position.x);
        destinationRect.y = static_cast<int>(transform.position.y);
        destinationRect.w = sprite.spriteMapLocation.w;
        destinationRect.h = sprite.spriteMapLocation.h;

        //SDL_SetRenderDrawColor(renderer, 255, 20, 10, 255);
        //SDL_RenderFillRect(renderer, &destinationRect);
        // TODO
        SDL_Texture * tex = assetStore->getTexture(sprite.assetId);
        SDL_RenderCopyEx(renderer, tex, &sprite.spriteMapLocation, &destinationRect, transform.rotation, NULL, SDL_FLIP_NONE);
      }
    }
};

#endif
