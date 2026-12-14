#include "game.hpp"
//#include <memory>
#include "SDL.h"
#include "SDL_timer.h"
#include "../logger/logger.hpp"
// #include "../resources/resource-manager.hpp"
// #include "../objects/simple-object.hpp"
#include "../ECS/ECS.hpp"

#include "../Components/TransformComponent.hpp"
#include "../Components/RigidBodyComponent.hpp"
#include "../Components/SpriteComponent.hpp"

#include "../Systems/MovementSystem.hpp"
#include "../Systems/RenderSystem.hpp"
#include "SDL_video.h"
#include <stdio.h>

#include <memory>

#ifdef FIXED_FRAME_RATE
int const FPS = 30;
int const MILLISEC_PER_FRAME = 1000./FPS;
#endif

Game::Game(int argc, char * argv[]) {
  if (argc >= 1) {
    puts(argv[0]);
  }

  windowWidth = 800;
  windowHeight = 600;

  m_registry = std::make_unique<Registry>();
  m_assetStore = std::make_unique<AssetStore>();
}

Game::~Game() {}

bool Game::initialize() {

  if (SDL_Init(SDL_INIT_EVERYTHING)) {
    Logger::Error("error initializing SDL");
    return false;
  }

#ifdef FAKE_FULLSCREEN
    SDL_DisplayMode displayMode;
    SDL_GetCurrentDisplayMode(0, &displayMode);
    windowWidth = displayMode.w;
    windowHeight = displayMode.h;
#endif

  m_window = SDL_CreateWindow(
      NULL,
      SDL_WINDOWPOS_CENTERED,
      SDL_WINDOWPOS_CENTERED,
      windowWidth,
      windowHeight,
      SDL_WINDOW_SHOWN
      /*| SDL_WINDOW_ALLOW_HIGHDPI*/
      /*| SDL_WINDOW_BORDERLESS*/);

  if (!m_window) {
    Logger::Error("error creating window");
    return false;
  }
  m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!m_renderer) {
    Logger::Error("error creating renderer");
    return false;
  }

  Logger::Log("Load assets");
  // add assets to the asset store
  m_assetStore->addTexture(m_renderer, "tank-image", "./assets/images/tank-panther-right.png");
  m_assetStore->addTexture(m_renderer, "truck-image", "./assets/images/truck-ford-right.png");

  Logger::Log("Create systems");
  // add systems
  m_registry->addSystem<MovementSystem>();
  m_registry->addSystem<RenderSystem>(m_renderer);

  Logger::Log("Create entities");
  Entity aTruck = m_registry->createEntity();
  aTruck.addComponent<SpriteComponent>("truck-image", 32, 32, 0, 0);
  aTruck.addComponent<TransformComponent>(glm::vec2(30.0, 30.0));
  aTruck.addComponent<RigidBodyComponent>(glm::vec2(10.0, 0.0));

  Entity aTank = m_registry->createEntity();
  aTank.addComponent<SpriteComponent>("tank-image", 32, 32, 0, 0);
  aTank.addComponent<TransformComponent>(glm::vec2(30.0, 30.0));
  aTank.addComponent<RigidBodyComponent>(glm::vec2(0.0, 10.0));

//#ifndef FAKE_FULLSCREEN
//  SDL_SetWindowFullscreen(m_window, SDL_WINDOW_FULLSCREEN);
//#endif

  return true;
}

void Game::run() {
  isRunning = true;
  millisecsPrevFrame = SDL_GetTicks();
  while (isRunning) {
    processEvents();
    update();
    render();
  }
}

void Game::dispose() {
  SDL_DestroyRenderer(m_renderer);
  SDL_DestroyWindow(m_window);
  SDL_Quit();
}

void Game::processEvents() {
  SDL_Event evt;
  bool isQuit = false;
  while (SDL_PollEvent(&evt) && !isQuit){
    switch (evt.type) {
      case SDL_QUIT: isQuit = true; break;
      case SDL_KEYDOWN:
         if (evt.key.keysym.sym == SDLK_ESCAPE) {
           isRunning = false;
         }
       break;
      default: {
          char buf[256] = {0};
          snprintf(buf, sizeof buf, "Unknown event 0x%X", static_cast<int>(evt.type));
          Logger::Log(buf);
        }
        break;
    }
  }
}

void Game::update() {
  double deltaTime = (SDL_GetTicks() - millisecsPrevFrame) / 1000.0;
#ifdef FIXED_FRAME_RATE
  unsigned int timeToWait = MILLISEC_PER_FRAME - (SDL_GetTicks() - illisecsPrevFrame);
  if (timeToWait <= MILLISEC_PER_FRAME) {
    SDL_Delay(timeToWait);
  }
#endif
  millisecsPrevFrame = SDL_GetTicks();

  // update systems
  m_registry->getSystem<MovementSystem>().update(deltaTime);

  // update registry (add/remove entities)
  // MUST BE AT THE END!
  m_registry->update();
}

void Game::render() {
  SDL_SetRenderDrawColor(m_renderer, 31, 31, 31, 255);
  SDL_RenderClear(m_renderer);

  //SDL_SetRenderDrawColor(m_renderer, 31, 250, 250, 255);
  //SDL_Rect rect = { 380, 280, 40, 40};
  //SDL_RenderFillRect(m_renderer, &rect);

  //for (auto obj : m_objects) {
  //  obj->render(m_renderer);
  //}
  m_registry->getSystem<RenderSystem>().render(m_assetStore);

  SDL_RenderPresent(m_renderer);
}
