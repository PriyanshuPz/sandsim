#include <SDL2/SDL.h>

#include "simulation.h"

int main(int argc, char** args) {
  Simulation sim(640, 480, 10);
  sim.init();

  bool running = true;
  while (running) {
    running = sim.processEvents();
    sim.update();
    sim.render();
    SDL_Delay(8);
  }

  sim.cleanup();
  return 0;
}
