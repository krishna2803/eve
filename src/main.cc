#include "core/engine.hh"
#include "utils/logger.hh"

int main() {
  using eve::Engine;
  using eve::Logger;

  Logger::Get().init();
  Engine e{800, 600};
  e.init();
  e.run();
  e.cleanup();

  return 0;
}
