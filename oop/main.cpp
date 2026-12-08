#include <cstdlib>
#include <ctime>

#include "GameMenu.h"

int main() {
  srand(time(0));
  GameMenu menu;
  menu.run();
  return 0;
}