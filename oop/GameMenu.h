#ifndef GAME_MENU_H
#define GAME_MENU_H

#include <string>

#include "DefaultVisualStyle.h"
#include "FileVisualStyle.h"
#include "FixedLevelGenerator.h"
#include "Game.h"
#include "GameDifficulty.h"
#include "GameModeType.h"
#include "InputHandler.h"
#include "Renderer.h"

class GameMenu {
 private:
  const std::string kSaveFilename = "savegame.txt";
  const int kDefaultWidth = 10;
  const int kDefaultHeight = 10;

  InputHandler input_;
  Renderer<FixedLevelGenerator> renderer_;

  void start_new_game();
  void load_saved_game();
  bool ask_use_file_style();
  GameDifficulty ask_difficulty();

  template <typename Style>
  bool run_fixed_mode(bool load_save = false,
                      GameDifficulty diff = GameDifficulty::EASY);

  template <typename Style>
  bool run_random_mode(bool load_save = false,
                       GameDifficulty diff = GameDifficulty::EASY);

  template <typename Style>
  bool run_endless_mode(bool load_save = false,
                        GameDifficulty diff = GameDifficulty::EASY);

 public:
  GameMenu() = default;
  void run();
};

#endif
