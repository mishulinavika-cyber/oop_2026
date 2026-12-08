#ifndef GAME_H
#define GAME_H

#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

#include "AbilityResult.h"
#include "Burning.h"
#include "DifficultySettings.h"
#include "Factory.h"
#include "GameController.h"
#include "GameDifficulty.h"
#include "GameModeType.h"
#include "LevelGenerator.h"
#include "Observer.h"
#include "Overload.h"
#include "SaveManager.h"
#include "Shield.h"
#include "Slowdown.h"

template <typename T>
class Game {
 private:
  const int kEnergyRegenPerTurn = 5;

  GameController controller_;
  bool is_game_over_ = false;
  bool is_player_dead_ = false;
  bool is_level_completed_ = false;
  std::vector<Observer<T>*> observers_;
  T level_generator_;
  int current_level_ = 1;
  DifficultySettings difficulty_settings_;
  bool ability_used_this_turn_ = false;

  void notify_observers();
  void update_game_state();
  void apply_random_status_to_player();

 public:
  template <typename... Args>
  explicit Game(Args&&... args);

  ~Game() = default;
  Game(const Game<T>&) = delete;
  Game<T>& operator=(const Game<T>&) = delete;

  bool next_level();
  int get_current_level() const;
  bool is_game_over() const;
  bool is_player_dead() const;
  bool is_level_completed() const;
  int get_initial_enemy_count() const;
  int get_alive_enemy_count() const;

  const GameField& get_field() const;
  GameField& get_field_mutable();
  const std::vector<Robot*>& get_robots() const;
  Robot* get_player() const;
  const std::vector<Factory*>& get_factories() const;

  void attach_observer(Observer<T>* observer);
  void detach_observer(Observer<T>* observer);

  void player_move(int dx, int dy, int max_distance = -1);
  void computer_turn();
  void update_visibility();
  void set_cell_passable(int x, int y, bool is_passable);
  void set_passability_cost(int x, int y, int cost);
  void add_robot(Robot* robot);
  void add_factory(Factory* factory);
  AbilityResult use_player_ability(int target_x = -1, int target_y = -1,
                                   Ability* ability = nullptr);

  void save_to_file(const std::string& filename, GameModeType mode) const;
  void load_from_file(const std::string& filename, GameModeType expected_mode);

  void set_difficulty(GameDifficulty diff);
  const DifficultySettings& get_difficulty_settings() const;
};

template <typename T>
template <typename... Args>
Game<T>::Game(Args&&... args)
    : controller_(10, 10), level_generator_(std::forward<Args>(args)...) {
  if (!level_generator_.generate_level(controller_, current_level_)) {
    throw std::runtime_error("Failed to generate initial level");
  }

  update_visibility();
}

template <typename T>
int Game<T>::get_current_level() const {
  return current_level_;
}

template <typename T>
bool Game<T>::is_level_completed() const {
  return is_level_completed_;
}

template <typename T>
bool Game<T>::is_game_over() const {
  return is_game_over_;
}

template <typename T>
bool Game<T>::is_player_dead() const {
  return is_player_dead_;
}

template <typename T>
int Game<T>::get_initial_enemy_count() const {
  return controller_.get_initial_enemy_count();
}

template <typename T>
int Game<T>::get_alive_enemy_count() const {
  return controller_.get_alive_enemy_count();
}

template <typename T>
const GameField& Game<T>::get_field() const {
  return controller_.get_field();
}

template <typename T>
GameField& Game<T>::get_field_mutable() {
  return controller_.get_field_mutable();
}

template <typename T>
const std::vector<Robot*>& Game<T>::get_robots() const {
  return controller_.get_robots();
}

template <typename T>
const std::vector<Factory*>& Game<T>::get_factories() const {
  return controller_.get_factories();
}

template <typename T>
Robot* Game<T>::get_player() const {
  Robot* player = nullptr;
  for (Robot* robot : controller_.get_robots()) {
    if (robot->is_player()) {
      player = robot;
    }
  }
  return player;
}

template <typename T>
void Game<T>::attach_observer(Observer<T>* observer) {
  if (observer != nullptr) {
    observers_.push_back(observer);
  }
}

template <typename T>
void Game<T>::detach_observer(Observer<T>* observer) {
  for (auto it = observers_.begin(); it != observers_.end(); ++it) {
    if (*it == observer) {
      observers_.erase(it);
      break;
    }
  }
}

template <typename T>
void Game<T>::player_move(int dx, int dy, int max_distance) {
  if (!is_game_over_) {
    Robot* player = get_player();
    if (player != nullptr) {
      controller_.move_robot(*player, dx, dy, max_distance);
    }
    update_game_state();
  }
}

template <typename T>
void Game<T>::computer_turn() {
  if (!is_game_over_) {
    ability_used_this_turn_ = false;
    controller_.process_robots_turns();
    for (Robot* robot : controller_.get_robots()) {
      if (robot->is_enemy() && robot->get_health() > 0 &&
          robot->get_ability() != nullptr) {
        controller_.use_robot_ability(*robot);
      }
      robot->tick_statuses();
    }
    controller_.restore_energy_all(kEnergyRegenPerTurn);
    controller_.process_factories();

    if (difficulty_settings_.has_modifier(
            GameModifier::RANDOM_STATUS_EACH_TURN)) {
      apply_random_status_to_player();
    }

    update_game_state();
  }
}

template <typename T>
void Game<T>::update_visibility() {
  Robot* player = get_player();
  if (player != nullptr) {
    controller_.get_field_mutable().reveal_area(
        player->get_x(), player->get_y(), player->get_visibility());
  }
}

template <typename T>
void Game<T>::set_cell_passable(int x, int y, bool is_passable) {
  controller_.get_field_mutable().set_cell_passable(x, y, is_passable);
}

template <typename T>
void Game<T>::set_passability_cost(int x, int y, int cost) {
  controller_.get_field_mutable().set_passability_cost(x, y, cost);
}

template <typename T>
void Game<T>::add_robot(Robot* robot) {
  controller_.add_robot(robot);
}

template <typename T>
void Game<T>::add_factory(Factory* factory) {
  controller_.add_factory(factory);
}

template <typename T>
AbilityResult Game<T>::use_player_ability(int target_x, int target_y,
                                          Ability* ability) {
  AbilityResult result = AbilityResult::INVALID_TARGET;
  if (!is_game_over_) {
    Robot* player = get_player();
    if (player) {
      if (difficulty_settings_.has_modifier(
              GameModifier::ONE_ABILITY_PER_TURN) &&
          ability_used_this_turn_) {
        result = AbilityResult::OVERLOADED;
      } else {
        if (!ability) ability = player->get_ability();

        if (ability) {
          result = ability->use(*player, controller_, target_x, target_y);
          if (result == AbilityResult::SUCCESS) {
            ability_used_this_turn_ = true;
            update_game_state();
          }
        }
      }
    }
  }
  return result;
}

template <typename T>
void Game<T>::notify_observers() {
  for (Observer<T>* observer : observers_) {
    observer->update(*this);
  }
}

template <typename T>
void Game<T>::update_game_state() {
  Robot* player = get_player();
  if (player != nullptr && player->get_health() <= 0) {
    is_player_dead_ = true;
    is_game_over_ = true;
  }
  controller_.remove_dead_robots();
  if (!is_game_over_ && controller_.get_alive_enemy_count() == 0) {
    is_level_completed_ = true;
    if (!level_generator_.has_next_level(current_level_)) {
      is_game_over_ = true;
    }
  }
  if (is_game_over_) {
    notify_observers();
  }
}

template <typename T>
bool Game<T>::next_level() {
  if (!level_generator_.has_next_level(current_level_)) {
    is_level_completed_ = true;
    is_game_over_ = true;
    notify_observers();
    return false;
  }

  controller_.clear_level();

  current_level_++;
  if (!level_generator_.generate_level(controller_, current_level_)) {
    return false;
  }

  Robot* player = get_player();
  if (player != nullptr) {
    player->restore_energy(player->get_max_energy());
    if (!difficulty_settings_.has_modifier(
            GameModifier::KEEP_STATUSES_ON_LEVEL_UP)) {
      player->clear_all_statuses();
    }
  }

  is_level_completed_ = false;
  is_game_over_ = false;
  is_player_dead_ = false;
  update_visibility();

  return true;
}

template <typename T>
void Game<T>::save_to_file(const std::string& filename,
                           GameModeType mode) const {
  SaveManager savemanager;
  savemanager.save_game(filename, mode, current_level_, difficulty_settings_,
                        controller_);
}

template <typename T>
void Game<T>::load_from_file(const std::string& filename,
                             GameModeType expected_mode) {
  SaveManager savemanager;
  int loaded_level = 1;
  DifficultySettings loaded_difficulty;
  savemanager.load_game(filename, expected_mode, loaded_level,
                        loaded_difficulty, controller_);
  current_level_ = loaded_level;
  difficulty_settings_ = loaded_difficulty;
  ability_used_this_turn_ = false;
  is_game_over_ = false;
  is_player_dead_ = false;
  is_level_completed_ = (controller_.get_alive_enemy_count() == 0 &&
                         !level_generator_.has_next_level(current_level_));
  update_visibility();
}

template <typename T>
void Game<T>::set_difficulty(GameDifficulty difficulty) {
  difficulty_settings_ = DifficultySettings(difficulty);
  double mult = difficulty_settings_.get_enemy_stat_multiplier();
  controller_.set_enemy_multiplier(mult);

  for (Robot* robot : controller_.get_robots()) {
    if (robot->is_enemy() && mult != 1.0) {
      robot->scale_stats(mult);
    }
  }
}

template <typename T>
const DifficultySettings& Game<T>::get_difficulty_settings() const {
  return difficulty_settings_;
}

template <typename T>
void Game<T>::apply_random_status_to_player() {
  Robot* player = get_player();
  if (player == nullptr || player->get_health() <= 0) return;

  int roll = rand() % 4;
  if (roll == 0) {
    player->add_status(new Burning(3));
  } else if (roll == 1) {
    player->add_status(new Slowdown(2));
  } else if (roll == 2) {
    player->add_status(new Overload(2));
  } else {
    player->add_status(new Shield(2));
  }
}

#endif