#pragma once
#include <SDL2/SDL.h>

#include <vector>

class Simulation {
 public:
  Simulation(int width, int height, int cellSize);

  void init();
  bool processEvents();
  void update();
  void render();
  void cleanup();
  void drawGridTexture();

 private:
  int width, height, cellSize, cols, rows;
  bool pressing;
  SDL_Window* window;
  SDL_Renderer* renderer;
  SDL_Texture* gridTex;

  std::vector<std::vector<uint8_t>> grid;
  std::vector<std::vector<uint8_t>> nextGrid;

  void drawGridLines();
};
