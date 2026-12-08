#include "GameMenu.h"

#include <exception>

#include "EndlessLevelGenerator.h"
#include "GameLoop.h"
#include "RandomLevelGenerator.h"
#include "SaveManager.h"

void GameMenu::run() {
  bool is_running = true;

  while (is_running) {
    renderer_.show_main_menu();
    int main_choice = input_.get_int_input(1, 3, "Ваш выбор (1-3): ");

    if (main_choice == 3) {
      is_running = false;
    } else if (main_choice == 2) {
      load_saved_game();
    } else if (main_choice == 1) {
      start_new_game();
    }
  }

  renderer_.show_message("\nСпасибо за игру!");
}

bool GameMenu::ask_use_file_style() {
  renderer_.show_visual_style_menu();
  int style_choice = input_.get_int_input(1, 2, "Ваш выбор (1-2): ");
  return style_choice == 2;
}

GameDifficulty GameMenu::ask_difficulty() {
  renderer_.show_difficulty_menu();
  int choice = input_.get_int_input(1, 3, "Ваш выбор (1-3): ");
  if (choice == 1) return GameDifficulty::EASY;
  if (choice == 2) return GameDifficulty::NORMAL;
  return GameDifficulty::HARD;
}

void GameMenu::start_new_game() {
  renderer_.show_mode_menu();
  int mode = input_.get_int_input(1, 3, "Ваш выбор (1-3): ");
  bool use_file_style = ask_use_file_style();
  GameDifficulty diff = ask_difficulty();

  try {
    bool need_load_switch = false;
    if (mode == 1) {
      need_load_switch = use_file_style
                             ? run_fixed_mode<FileVisualStyle>(false, diff)
                             : run_fixed_mode<DefaultVisualStyle>(false, diff);
    } else if (mode == 2) {
      need_load_switch = use_file_style
                             ? run_random_mode<FileVisualStyle>(false, diff)
                             : run_random_mode<DefaultVisualStyle>(false, diff);
    } else if (mode == 3) {
      need_load_switch =
          use_file_style ? run_endless_mode<FileVisualStyle>(false, diff)
                         : run_endless_mode<DefaultVisualStyle>(false, diff);
    }
    if (need_load_switch) {
      load_saved_game();
    }
  } catch (const std::exception& e) {
    renderer_.show_message(std::string("\n[ОШИБКА] ") + e.what());
  }
}

void GameMenu::load_saved_game() {
  bool use_file_style = ask_use_file_style();

  try {
    bool keep_loading = true;
    while (keep_loading) {
      SaveManager saver;
      GameModeType saved_mode = saver.peek_save_mode(kSaveFilename);

      if (saved_mode == GameModeType::FIXED) {
        keep_loading = use_file_style
                           ? run_fixed_mode<FileVisualStyle>(true)
                           : run_fixed_mode<DefaultVisualStyle>(true);
      } else if (saved_mode == GameModeType::RANDOM) {
        keep_loading = use_file_style
                           ? run_random_mode<FileVisualStyle>(true)
                           : run_random_mode<DefaultVisualStyle>(true);
      } else {
        keep_loading = use_file_style
                           ? run_endless_mode<FileVisualStyle>(true)
                           : run_endless_mode<DefaultVisualStyle>(true);
      }
    }
  } catch (const std::exception& e) {
    renderer_.show_message(std::string("\n[ОШИБКА ЗАГРУЗКИ] ") + e.what());
  }
}

template <typename Style>
bool GameMenu::run_fixed_mode(bool load_save, GameDifficulty diff) {
  Game<FixedLevelGenerator> game("levels.txt");
  if (load_save) {
    game.load_from_file(kSaveFilename, GameModeType::FIXED);
  } else {
    game.set_difficulty(diff);
  }
  GameLoop<FixedLevelGenerator, Style> loop(game, GameModeType::FIXED);
  return loop.run();
}

template <typename Style>
bool GameMenu::run_random_mode(bool load_save, GameDifficulty diff) {
  Game<RandomLevelGenerator<5>> game(kDefaultWidth, kDefaultHeight);
  if (load_save) {
    game.load_from_file(kSaveFilename, GameModeType::RANDOM);
  } else {
    game.set_difficulty(diff);
  }
  GameLoop<RandomLevelGenerator<5>, Style> loop(game, GameModeType::RANDOM);
  return loop.run();
}

template <typename Style>
bool GameMenu::run_endless_mode(bool load_save, GameDifficulty diff) {
  Game<EndlessLevelGenerator> game(kDefaultWidth, kDefaultHeight);
  if (load_save) {
    game.load_from_file(kSaveFilename, GameModeType::ENDLESS);
  } else {
    game.set_difficulty(diff);
  }
  GameLoop<EndlessLevelGenerator, Style> loop(game, GameModeType::ENDLESS);
  return loop.run();
}
