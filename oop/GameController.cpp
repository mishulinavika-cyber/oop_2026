#include "GameController.h"

#include <cstdlib>
#include <stdexcept>
#include <utility>

#include "Ability.h"

GameController::GameController(int width, int height) : field_(width, height) {}

GameController::~GameController() {
  for (Robot* robot : robots_) {
    delete robot;
  }
  robots_.clear();
  for (Factory* factory : factories_) {
    delete factory;
  }
  factories_.clear();
}

void GameController::get_random_direction(int& dx, int& dy) const {
  int dir = rand() % 4;
  dx = 0;
  dy = 0;
  if (dir == 0)
    dy = -1;
  else if (dir == 1)
    dy = 1;
  else if (dir == 2)
    dx = -1;
  else if (dir == 3)
    dx = 1;
}

void GameController::add_robot(Robot* robot) {
  if (robot == nullptr) {
    throw std::invalid_argument("Can't add a null robot");
  }

  int x = robot->get_x();
  int y = robot->get_y();

  if (!field_.is_valid_coordinate(x, y)) {
    throw std::invalid_argument("Can't place robot outside the field");
  }
  if (!is_cell_passable(x, y)) {
    throw std::invalid_argument("Can't place robot on an impassable cell");
  }
  if (get_robot_at(x, y) != nullptr) {
    throw std::invalid_argument("Can't place robot on top of another robot");
  }

  if (robot->is_enemy()) {
    if (enemy_multiplier_ != 1.0) {
      robot->scale_stats(enemy_multiplier_);
    }
    initial_enemy_count_++;
  }

  robots_.push_back(robot);
}

void GameController::add_factory(Factory* factory) {
  if (factory == nullptr) {
    throw std::invalid_argument("Cannot add a null factory");
  }

  int fx = factory->get_x();
  int fy = factory->get_y();
  if (!field_.is_valid_coordinate(fx, fy) ||
      !field_.is_valid_coordinate(fx + 1, fy + 1)) {
    throw std::invalid_argument("Factory doesn't fit on the field");
  }

  for (int dy = 0; dy < 2; ++dy) {
    for (int dx = 0; dx < 2; ++dx) {
      if (!field_.is_passable(fx + dx, fy + dy)) {
        throw std::invalid_argument("Can't build factory on impassable cells");
      }
      if (get_robot_at(fx + dx, fy + dy) != nullptr) {
        throw std::invalid_argument("Can't build factory on top of a robot");
      }
    }
  }

  for (Factory* existing : factories_) {
    if (existing->is_factory_cell(fx, fy) ||
        existing->is_factory_cell(fx + 1, fy) ||
        existing->is_factory_cell(fx, fy + 1) ||
        existing->is_factory_cell(fx + 1, fy + 1)) {
      throw std::invalid_argument("Factories can't overlap");
    }
  }

  field_.set_cell_passable(fx, fy, false);
  field_.set_cell_passable(fx + 1, fy, false);
  field_.set_cell_passable(fx, fy + 1, false);
  field_.set_cell_passable(fx + 1, fy + 1, false);

  factories_.push_back(factory);
}

Robot* GameController::get_robot_at(int x, int y) const {
  Robot* found = nullptr;

  for (Robot* robot : robots_) {
    if (robot->get_x() == x && robot->get_y() == y && robot->get_health() > 0) {
      found = robot;
    }
  }
  return found;
}

bool GameController::is_cell_passable(int x, int y) const {
  return field_.is_passable(x, y);
}

int GameController::move_robot(Robot& robot, int dx, int dy, int max_distance) {
  if (robot.has_status("Замедление")) {
    return 0;
  }
  int steps_moved = 0;
  bool can_move = true;

  if (dx != 0) dx = (dx > 0) ? 1 : -1;
  if (dy != 0) dy = (dy > 0) ? 1 : -1;

  if ((dx != 0 && dy != 0) || (dx == 0 && dy == 0)) {
    can_move = false;
  }

  int speed_to_use = (max_distance > 0) ? max_distance : robot.get_speed();
  int remaining_speed = speed_to_use;
  int cur_x = robot.get_x();
  int cur_y = robot.get_y();

  while (remaining_speed > 0 && can_move) {
    int next_x = cur_x + dx;
    int next_y = cur_y + dy;

    if (!field_.is_valid_coordinate(next_x, next_y)) {
      can_move = false;
    } else if (!is_cell_passable(next_x, next_y)) {
      can_move = false;
    } else {
      Robot* target = get_robot_at(next_x, next_y);
      if (target != nullptr) {
        target->interact(robot);
        can_move = false;
      } else {
        int cell_cost = field_.get_cell_passability_cost(next_x, next_y);
        remaining_speed -= cell_cost;

        cur_x = next_x;
        cur_y = next_y;
        steps_moved++;
      }
    }
  }
  if (steps_moved > 0 && robot.get_health() > 0) {
    robot.set_position(cur_x, cur_y);
    apply_cell_statuses_to_robot(robot, cur_x, cur_y);
  }
  return steps_moved;
}
void GameController::process_factories() {
  for (Factory* factory : factories_) {
    factory->on_turn();
    if (factory->should_spawn()) {
      spawn_enemy_from_factory(*factory);
      factory->reset_spawn_counter();
    }
  }
}

void GameController::spawn_enemy_from_factory(const Factory& factory) {
  bool spawned = false;
  int fx = factory.get_x();
  int fy = factory.get_y();
  int spawn_x = 0;
  int spawn_y = 0;

  for (int dy = -1; dy <= 2 && !spawned; ++dy) {
    for (int dx = -1; dx <= 2 && !spawned; ++dx) {
      if (dx < 0 || dx >= 2 || dy < 0 || dy >= 2) {
        int nx = fx + dx;
        int ny = fy + dy;
        if (field_.is_valid_coordinate(nx, ny) && is_cell_passable(nx, ny) &&
            get_robot_at(nx, ny) == nullptr) {
          spawn_x = nx;
          spawn_y = ny;
          spawned = true;
        }
      }
    }
  }
  if (spawned) {
    Robot* enemy = factory.spawn_enemy(spawn_x, spawn_y);

    if (enemy_multiplier_ != 1.0) {
      enemy->scale_stats(enemy_multiplier_);
    }

    initial_enemy_count_++;
    robots_.push_back(enemy);
  }
}

const GameField& GameController::get_field() const { return field_; }

const std::vector<Robot*>& GameController::get_robots() const {
  return robots_;
}

const std::vector<Factory*>& GameController::get_factories() const {
  return factories_;
}

int GameController::get_initial_enemy_count() const {
  return initial_enemy_count_;
}

int GameController::get_alive_enemy_count() const {
  int count = 0;
  for (Robot* robot : robots_) {
    if (robot->is_enemy()) {
      count++;
    }
  }
  return count;
}

GameField& GameController::get_field_mutable() { return field_; }

void GameController::remove_dead_robots() {
  std::vector<Robot*> alive_robots;
  int killed_enemies = 0;

  for (Robot* robot : robots_) {
    if (robot->get_health() > 0) {
      alive_robots.push_back(robot);
    } else {
      if (robot->is_enemy()) {
        killed_enemies++;
      }
      delete robot;
    }
  }

  robots_ = alive_robots;

  if (killed_enemies > 0) {
    for (Robot* r : robots_) {
      if (r->is_player()) {
        r->gain_xp(kXpPerEnemyKill * killed_enemies);
      }
    }
  }
}

void GameController::restore_energy_all(int amount) {
  for (Robot* robot : robots_) {
    robot->restore_energy(amount);
  }
}

void GameController::process_robots_turns() {
  for (Robot* robot : robots_) {
    if (robot->get_health() > 0 && !robot->is_player()) {
      int dx = 0, dy = 0;
      get_random_direction(dx, dy);
      move_robot(*robot, dx, dy);
    }
  }
}

void GameController::use_robot_ability(Robot& robot) {
  Ability* ability = robot.get_ability();

  if (robot.has_status("Перегрузка")) {
    robot.remove_status("Перегрузка");
    return;
  }

  if (ability != nullptr && robot.get_energy() >= ability->get_energy_cost()) {
    if (!ability->requires_target()) {
      ability->use(robot, *this);
    } else {
      std::string ability_name = ability->get_name();
      int robot_x = robot.get_x();
      int robot_y = robot.get_y();
      int radius = (ability_name == "Дальний удар") ? 3 : 5;

      std::vector<std::pair<int, int>> valid_targets;
      for (int dy = -radius; dy <= radius; ++dy) {
        for (int dx = -radius; dx <= radius; ++dx) {
          int dist = std::abs(dx) + std::abs(dy);
          int target_x = robot_x + dx;
          int target_y = robot_y + dy;

          if (dist <= radius &&
              field_.is_valid_coordinate(target_x, target_y)) {
            if (ability_name == "Дальний удар") {
              Robot* target = get_robot_at(target_x, target_y);
              if (target != nullptr && target->get_health() > 0 &&
                  target->is_enemy() != robot.is_enemy()) {
                valid_targets.push_back({target_x, target_y});
              }
            } else if (ability_name == "Телепортация") {
              if (field_.is_passable(target_x, target_y) &&
                  get_robot_at(target_x, target_y) == nullptr) {
                valid_targets.push_back({target_x, target_y});
              }
            }
          }
        }
      }

      if (!valid_targets.empty()) {
        int random_idx = rand() % valid_targets.size();
        int target_x = valid_targets[random_idx].first;
        int target_y = valid_targets[random_idx].second;
        ability->use(robot, *this, target_x, target_y);
      }
    }
  }
}

void GameController::apply_cell_statuses_to_robot(Robot& robot, int x, int y) {
  Cell& cell = field_.get_cell_mutable(x, y);
  const std::vector<Status*>& statuses = cell.get_statuses();

  if (statuses.empty()) {
    return;
  }

  if (robot.is_player()) {
    for (size_t i = 0; i < statuses.size(); ++i) {
      if (statuses[i]->is_item()) {
        Status* item = cell.remove_status(i);
        if (item != nullptr) {
          robot.add_status(item);
        }
        return;
      }
    }
  }

  std::vector<size_t> status_indices;
  for (size_t i = 0; i < statuses.size(); ++i) {
    if (!statuses[i]->is_item()) {
      status_indices.push_back(i);
    }
  }

  if (!status_indices.empty()) {
    size_t random_idx = status_indices[rand() % status_indices.size()];
    Status* picked = cell.remove_status(random_idx);
    if (picked != nullptr) {
      robot.add_status(picked);
    }
  }
}

void GameController::clear_level() {
  std::vector<Robot*> player_robots;
  for (Robot* robot : robots_) {
    if (robot->is_player()) {
      player_robots.push_back(robot);
    } else {
      delete robot;
    }
  }
  robots_ = player_robots;
  initial_enemy_count_ = 0;

  for (Factory* factory : factories_) {
    delete factory;
  }
  factories_.clear();

  int w = field_.get_width();
  int h = field_.get_height();
  field_ = GameField(w, h);
}

void GameController::set_initial_enemy_count(int count) {
  if (count < 0) {
    throw std::invalid_argument("Initial enemy count cannot be negative");
  }
  initial_enemy_count_ = count;
}

void GameController::swap_state(GameController& other) {
  std::swap(field_, other.field_);
  std::swap(robots_, other.robots_);
  std::swap(factories_, other.factories_);
  std::swap(initial_enemy_count_, other.initial_enemy_count_);
  std::swap(enemy_multiplier_, other.enemy_multiplier_);
}

void GameController::set_enemy_multiplier(double mult) {
  if (mult <= 0.0) {
    throw std::invalid_argument("Enemy multiplier must be positive");
  }
  enemy_multiplier_ = mult;
}

double GameController::get_enemy_multiplier() const {
  return enemy_multiplier_;
}