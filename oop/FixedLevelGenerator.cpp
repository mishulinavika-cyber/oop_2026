#include "FixedLevelGenerator.h"

#include <fstream>
#include <stdexcept>

#include "Factory.h"
#include "Heal.h"
#include "Robot.h"
#include "Teleportation.h"

FixedLevelGenerator::FixedLevelGenerator(const std::string& filename)
    : filename_(filename), total_levels_(0), current_level_(0) {
  std::ifstream file(filename_);
  if (!file.is_open()) {
    throw std::runtime_error("Не удалось открыть файл уровней: " + filename_);
  }

  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (line.find("[LEVEL ") == 0) {
      total_levels_++;
    }
  }
}

bool FixedLevelGenerator::generate_level(GameController& controller,
                                         int level_number) {
  if (level_number < 1 || level_number > total_levels_) {
    throw std::out_of_range("Уровень " + std::to_string(level_number) +
                            " не существует");
  }
  current_level_ = level_number;
  return load_level_from_file(controller, level_number);
}

bool FixedLevelGenerator::has_next_level(int current_level) const {
  return current_level < total_levels_;
}

int FixedLevelGenerator::get_total_levels() const { return total_levels_; }

std::istringstream FixedLevelGenerator::get_next_data_line(
    std::ifstream& file) const {
  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (!line.empty() && line[0] != '#') {
      return std::istringstream(line);
    }
  }
  throw std::runtime_error("Неожиданный конец файла уровней: " + filename_);
}

bool FixedLevelGenerator::load_level_from_file(GameController& controller,
                                               int level_number) {
  std::ifstream file(filename_);
  if (!file.is_open()) {
    throw std::runtime_error("Ошибка: не удалось открыть файл: " + filename_);
  }

  std::string line;
  std::string target_marker = "[LEVEL " + std::to_string(level_number) + "]";
  bool found = false;

  while (!found && std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (line == target_marker) {
      found = true;
    }
  }

  if (!found) {
    throw std::runtime_error("Уровень " + std::to_string(level_number) +
                             " не найден в файле");
  }

  int width, height, enemy_count, ally_count, factory_count, wall_count,
      difficult_count;
  get_next_data_line(file) >> width >> height >> enemy_count >> ally_count >>
      factory_count >> wall_count >> difficult_count;

  controller.get_field_mutable() = GameField(width, height);

  int player_x, player_y;
  get_next_data_line(file) >> player_x >> player_y;

  for (int i = 0; i < wall_count; ++i) {
    int wx, wy;
    get_next_data_line(file) >> wx >> wy;
    controller.get_field_mutable().set_cell_passable(wx, wy, false);
  }

  for (int i = 0; i < difficult_count; ++i) {
    int dx, dy, cost;
    get_next_data_line(file) >> dx >> dy >> cost;
    controller.get_field_mutable().set_passability_cost(dx, dy, cost);
  }

  place_or_reset_player(controller, player_x, player_y);

  load_robots(file, controller, enemy_count, true);
  load_robots(file, controller, ally_count, false);

  for (int i = 0; i < factory_count; ++i) {
    int x, y, cooldown, health, attack, energy, xp;
    char type;
    get_next_data_line(file) >> x >> y >> type >> cooldown >> health >>
        attack >> energy >> xp;
    controller.add_factory(
        new Factory(x, y, cooldown, health, attack, energy, xp));
  }

  controller.get_field_mutable().generate_cell_statuses(level_number);

  return true;
}

void FixedLevelGenerator::load_robots(std::ifstream& file,
                                      GameController& controller, int count,
                                      bool is_enemy) {
  for (int i = 0; i < count; ++i) {
    int x, y, health, attack, energy, xp;
    std::string ability_name;
    char type;
    get_next_data_line(file) >> x >> y >> type >> health >> attack >> energy >>
        xp >> ability_name;

    int speed = is_enemy ? 1 : 2;
    int visibility = is_enemy ? 5 : 3;
    Robot* robot = new Robot(health, attack, energy, xp, is_enemy, false, x, y,
                             speed, visibility);

    if (is_enemy) {
      if (ability_name == "Heal") {
        robot->add_ability(new Heal());
      } else if (ability_name == "Teleportation") {
        robot->add_ability(new Teleportation());
      }
    }

    controller.add_robot(robot);
  }
}