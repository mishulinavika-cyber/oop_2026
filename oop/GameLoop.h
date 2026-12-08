#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include <exception>
#include <string>

#include "Ability.h"
#include "AreaStrike.h"
#include "DefaultVisualStyle.h"
#include "Factory.h"
#include "Game.h"
#include "GameModeType.h"
#include "Heal.h"
#include "InputHandler.h"
#include "LevelGenerator.h"
#include "RangedStrike.h"
#include "Renderer.h"
#include "SaveManager.h"
#include "Teleportation.h"

template <typename T>
class Game;

template <typename T, typename Style = DefaultVisualStyle>
class GameLoop {
 private:
  const std::string kSaveFilename = "savegame.txt";

  Game<T>& game_;
  GameModeType mode_;
  Renderer<T, Style> renderer_;
  InputHandler input_;

  void check_level_up();
  void add_new_ability_to_player(Robot* player, int select);
  void handle_ability_use();
  Ability* select_ability(Robot* player);
  void handle_item_use();
  void handle_level_transition();
  void handle_save();
  bool handle_load();

 public:
  GameLoop(Game<T>& game, GameModeType mode);

  bool run();
};

template <typename T, typename Style>
void GameLoop<T, Style>::handle_level_transition() {
  if (game_.is_level_completed() && !game_.is_game_over()) {
    renderer_.show_message(
        "Уровень пройден! Нажмите любую клавишу для перехода к "
        "следующему уровню");
    input_.get_command();

    if (!game_.next_level()) {
      renderer_.show_message("Поздравляем! Вы прошли всю игру!");
    } else {
      renderer_.update(game_);
    }
  }
}

template <typename T, typename Style>
GameLoop<T, Style>::GameLoop(Game<T>& game, GameModeType mode)
    : game_(game), mode_(mode) {
  renderer_.set_input_handler(&input_);
  game_.attach_observer(&renderer_);
}

template <typename T, typename Style>
bool GameLoop<T, Style>::run() {
  renderer_.print_start_screen();
  input_.get_command();

  Robot* player = game_.get_player();
  if (player != nullptr && player->get_ability_count() == 0) {
    renderer_.show_ability_start_menu();
    int choice = input_.get_int_input(1, 4, "Введите номер (1-4): ");
    if (choice == 1)
      player->add_ability(new AreaStrike());
    else if (choice == 2)
      player->add_ability(new RangedStrike());
    else if (choice == 3)
      player->add_ability(new Heal());
    else if (choice == 4)
      player->add_ability(new Teleportation());
  }

  game_.update_visibility();
  renderer_.update(game_);

  bool switch_to_loaded_mode = false;
  bool is_running = true;

  while (!game_.is_game_over() && is_running) {
    Command cmd = input_.get_command();

    if (cmd.is_quit) {
      is_running = false;
    } else if (cmd.is_switch_display) {
      renderer_.switch_display_mode();
      renderer_.update(game_);
    } else if (cmd.is_ability) {
      handle_ability_use();
      handle_level_transition();
    } else if (cmd.is_valid) {
      game_.player_move(cmd.dx, cmd.dy, cmd.max_steps);
      if (!game_.is_game_over()) {
        game_.update_visibility();
        game_.computer_turn();
        check_level_up();
        renderer_.update(game_);
        handle_level_transition();
      }
    } else if (cmd.is_use_item) {
      handle_item_use();
    } else if (cmd.is_save) {
      handle_save();
    } else if (cmd.is_load) {
      if (handle_load()) {
        switch_to_loaded_mode = true;
        is_running = false;
      }
    }
  }
  game_.detach_observer(&renderer_);
  if (!switch_to_loaded_mode) {
    renderer_.print_end_screen(game_);
  }
  return switch_to_loaded_mode;
}

template <typename T, typename Style>
void GameLoop<T, Style>::check_level_up() {
  Robot* player = game_.get_player();
  if (player == nullptr) return;

  if (player->consume_level_up()) {
    int available_count = 0;
    if (!player->has_ability("Удар вокруг")) available_count++;
    if (!player->has_ability("Дальний удар")) available_count++;
    if (!player->has_ability("Лечение")) available_count++;
    if (!player->has_ability("Телепортация")) available_count++;

    bool can_learn_new = (available_count > 0);
    bool can_upgrade = !game_.get_difficulty_settings().has_modifier(
        GameModifier::NO_ABILITY_UPGRADE);

    if (!can_learn_new && !can_upgrade) {
      renderer_.show_message(
          "Повышение ранга! Все способности открыты, улучшение запрещено "
          "модификатором. Нажмите любую клавишу");
      input_.get_command();
      return;
    }

    renderer_.show_level_up_menu(player, can_learn_new, can_upgrade);
    int choice = can_learn_new ? 1 : 2;
    if (can_learn_new && can_upgrade) {
      choice = input_.get_int_input(1, 2, "");
    }

    if (choice == 1) {
      renderer_.show_new_ability_menu(player);
      int select = input_.get_int_input(1, available_count, "");
      add_new_ability_to_player(player, select);
    } else if (choice == 2) {
      renderer_.show_upgrade_ability_menu(player);
      int select = input_.get_int_input(1, player->get_ability_count(), "");
      player->get_ability(select - 1)->upgrade();
      renderer_.show_message("Способность улучшена! Нажмите любую клавишу");
      input_.get_command();
    }
  }
}

template <typename T, typename Style>
void GameLoop<T, Style>::add_new_ability_to_player(Robot* player, int select) {
  bool has_area = player->has_ability("Удар вокруг");
  bool has_ranged = player->has_ability("Дальний удар");
  bool has_heal = player->has_ability("Лечение");
  bool has_teleport = player->has_ability("Телепортация");

  Ability* new_ability = nullptr;
  int current_choice = 1;

  if (!has_area && select == current_choice) {
    new_ability = new AreaStrike();
  }
  if (!has_area) {
    current_choice++;
  }

  if (!has_ranged && select == current_choice) {
    new_ability = new RangedStrike();
  }
  if (!has_ranged) {
    current_choice++;
  }
  if (!has_heal && select == current_choice) {
    new_ability = new Heal();
  }
  if (!has_heal) {
    current_choice++;
  }
  if (!has_teleport && select == current_choice) {
    new_ability = new Teleportation();
  }

  if (new_ability != nullptr) {
    player->add_ability(new_ability);
    renderer_.show_message("Способность \"" + new_ability->get_name() +
                           "\" получена! Нажмите любую клавишу");
    input_.get_command();
  }
}

template <typename T, typename Style>
void GameLoop<T, Style>::handle_ability_use() {
  Robot* player = game_.get_player();
  if (player == nullptr || player->get_ability_count() == 0) {
    renderer_.show_no_ability_message(game_);
    input_.get_command();
    renderer_.update(game_);
    return;
  }

  if (player->has_status("Перегрузка")) {
    player->remove_status("Перегрузка");
    renderer_.show_ability_failure_message(game_, AbilityResult::OVERLOADED);
    input_.get_command();
    renderer_.update(game_);
    return;
  }

  Ability* selected_ability = select_ability(player);
  if (selected_ability == nullptr) return;

  AbilityResult result = AbilityResult::INVALID_TARGET;

  if (selected_ability->requires_target()) {
    int max_x = game_.get_field().get_width() - 1;
    int max_y = game_.get_field().get_height() - 1;

    int target_x =
        input_.get_int_input(-1, max_x, "Введите X цели (-1 для отмены): ");
    if (target_x == -1) {
      renderer_.show_message("Использование способности отменено.");
      renderer_.update(game_);
      return;
    }
    int target_y = input_.get_int_input(0, max_y, "Введите Y цели: ");
    result = game_.use_player_ability(target_x, target_y, selected_ability);

  } else {
    result = game_.use_player_ability(-1, -1, selected_ability);
  }

  if (result != AbilityResult::SUCCESS && !game_.is_game_over()) {
    renderer_.show_ability_failure_message(game_, result);
    input_.get_command();
    renderer_.update(game_);
    return;
  }

  if (!game_.is_game_over()) {
    game_.update_visibility();
    check_level_up();
    renderer_.update(game_);
  }
}

template <typename T, typename Style>
Ability* GameLoop<T, Style>::select_ability(Robot* player) {
  if (player->get_ability_count() == 1) {
    return player->get_ability();
  }

  renderer_.show_ability_selection_menu(player->get_abilities());
  int select = input_.get_int_input(1, player->get_ability_count(), "");
  return player->get_ability(select - 1);
}

template <typename T, typename Style>
void GameLoop<T, Style>::handle_item_use() {
  Robot* player = game_.get_player();

  renderer_.show_inventory_menu(player);

  if (!player || player->get_item_count() == 0) {
    input_.get_command();
    renderer_.update(game_);
    return;
  }

  int item_idx = player->get_item_count() + 1;
  int choice = input_.get_int_input(0, item_idx - 1, "");

  if (choice == 0) {
    renderer_.show_message("Действие отменено.");
  } else {
    int display_num = 1;
    bool used = false;
    for (size_t i = 0; i < player->get_statuses().size() && !used; ++i) {
      if (player->get_statuses()[i]->is_item()) {
        if (display_num == choice) {
          player->item_use(i);
          renderer_.show_message("Предмет успешно использован.");
          used = true;
        }
        display_num++;
      }
    }
  }

  renderer_.show_message("Нажмите любую клавишу для продолжения");
  input_.get_command();
  renderer_.update(game_);
}

template <typename T, typename Style>
void GameLoop<T, Style>::handle_save() {
  try {
    game_.save_to_file(kSaveFilename, mode_);
    renderer_.show_message("Игра успешно сохранена! Нажмите любую клавишу");
  } catch (const std::exception& e) {
    renderer_.show_message(std::string("[Ошибка сохранения] ") + e.what());
  }
  input_.get_command();
  renderer_.update(game_);
}

template <typename T, typename Style>
bool GameLoop<T, Style>::handle_load() {
  try {
    SaveManager saver;
    GameModeType saved_mode = saver.peek_save_mode(kSaveFilename);
    if (saved_mode != mode_) {
      return true;
    }
    game_.load_from_file(kSaveFilename, mode_);
    renderer_.show_message("Игра успешно загружена! Нажмите любую клавишу");
  } catch (const std::exception& e) {
    renderer_.show_message(std::string("[Ошибка загрузки] ") + e.what());
  }
  input_.get_command();
  renderer_.update(game_);
  return false;
}

#endif