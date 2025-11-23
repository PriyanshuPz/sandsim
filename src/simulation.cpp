#include "simulation.h"

Simulation::Simulation(int w, int h, int cs)
    : width(w),
      height(h),
      cellSize(cs),
      pressing(false),
      cols(w / cs),
      rows(h / cs),
      grid(cols, std::vector<uint8_t>(rows, 0)),
      nextGrid(cols, std::vector<uint8_t>(rows, 0)) {}

void Simulation::init() {
  SDL_Init(SDL_INIT_VIDEO);
  window = SDL_CreateWindow("SandSim", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, width, height, 0);
  renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  SDL_RenderSetLogicalSize(renderer, width, height);
  drawGridLines();
}

void Simulation::drawGridLines() {
  gridTex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                              SDL_TEXTUREACCESS_TARGET, width, height);

  SDL_SetRenderTarget(renderer, gridTex);
  SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
  SDL_RenderClear(renderer);
  SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);

  for (int x = 0; x <= cols; x++)
    SDL_RenderDrawLine(renderer, x * cellSize, 0, x * cellSize, height);

  for (int y = 0; y <= rows; y++)
    SDL_RenderDrawLine(renderer, 0, y * cellSize, width, y * cellSize);

  SDL_SetRenderTarget(renderer, nullptr);
}

bool Simulation::processEvents() {
  SDL_Event e;

  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_QUIT) return false;

    if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
      pressing = true;
    if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT)
      pressing = false;

    if (e.type == SDL_MOUSEMOTION && pressing) {
      int mx = e.motion.x / cellSize;
      int my = e.motion.y / cellSize;
      if (mx >= 0 && mx < cols && my >= 0 && my < rows) grid[mx][my] = 1;
    }
  }
  return true;
}

void Simulation::update() {
  for (int x = 0; x < cols; x++)
    std::fill(nextGrid[x].begin(), nextGrid[x].end(), 0);

  for (int x = 0; x < cols; x++) {
    for (int y = rows - 1; y >= 0; y--) {
      if (grid[x][y] == 1) {
        int moves[3][2] = {
            {0, 1},  // down
            {1, 1},  // down-right
            {-1, 1}  // down-left
        };

        bool moved = false;

        for (auto& m : moves) {
          int nx = x + m[0];
          int ny = y + m[1];

          // boundary check
          if (nx >= 0 && nx < cols && ny >= 0 && ny < rows) {
            if (grid[nx][ny] == 0) {
              nextGrid[nx][ny] = 1;
              moved = true;
              break;
            }
          }
        }

        if (!moved) {
          nextGrid[x][y] = 1;  // stay in place
        }
      }
    }
  }

  grid = nextGrid;
}

void Simulation::render() {
  SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
  SDL_RenderClear(renderer);

  SDL_RenderCopy(renderer, gridTex, NULL, NULL);

  SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
  for (int x = 0; x < cols; x++) {
    for (int y = 0; y < rows; y++) {
      if (grid[x][y] == 1) {
        SDL_Rect rect = {x * cellSize, y * cellSize, cellSize, cellSize};
        SDL_RenderFillRect(renderer, &rect);
      }
    }
  }

  SDL_RenderPresent(renderer);
}

void Simulation::drawGridTexture() {
  gridTex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                              SDL_TEXTUREACCESS_TARGET, width, height);
  SDL_SetRenderTarget(renderer, gridTex);

  SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
  SDL_RenderClear(renderer);
  SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);

  for (int x = 0; x <= cols; x++)
    SDL_RenderDrawLine(renderer, x * cellSize, 0, x * cellSize, height);

  for (int y = 0; y <= rows; y++)
    SDL_RenderDrawLine(renderer, 0, y * cellSize, width, y * cellSize);

  SDL_SetRenderTarget(renderer, NULL);
}

void Simulation::cleanup() {
  SDL_DestroyTexture(gridTex);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}