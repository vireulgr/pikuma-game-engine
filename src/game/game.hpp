#ifndef __GAME_H__
#define __GAME_H__
#include <memory>
#include "../AssetStore/AssetStore.hpp"

struct SDL_Window;
struct SDL_Renderer;
class Registry;

class Game {
public:
  Game(int argc, char * argv[]);
  ~Game();
  bool initialize();
  void run();
  void dispose();

  int windowWidth;
  int windowHeight;

protected:
  int color;
  bool isRunning;
  int millisecsPrevFrame;

  std::unique_ptr<Registry> m_registry;
  std::unique_ptr<AssetStore> m_assetStore;

  SDL_Window * m_window;
  SDL_Renderer * m_renderer;

  void processEvents();
  void update();
  void render();
};
#endif
