#include "SaveManager.h"

#include <stdexcept>

#include "AreaStrike.h"
#include "AttackBoost.h"
#include "Burning.h"
#include "EnergyPotion.h"
#include "Heal.h"
#include "HealthPotion.h"
#include "Overload.h"
#include "RangedStrike.h"
#include "Shield.h"
#include "Slowdown.h"
#include "Teleportation.h"

std::string SaveManager::mode_to_string(GameModeType mode) const {
  if (mode == GameModeType::FIXED) return "FIXED";
  if (mode == GameModeType::RANDOM) return "RANDOM";
  return "ENDLESS";
}

GameModeType SaveManager::string_to_mode(const std::string& str) const {
  if (str == "FIXED") return GameModeType::FIXED;
  if (str == "RANDOM") return GameModeType::RANDOM;
  if (str == "ENDLESS") return GameModeType::ENDLESS;
  throw std::runtime_error("Неизвестный режим игры в файле сохранения");
}

Ability* SaveManager::create_ability(const std::string& name,
                                     int upgrade_level) const {
  if (upgrade_level < 0) {
    throw std::runtime_error("Отрицательный уровень улучшения способности");
  }
  Ability* ability = nullptr;
  if (name == "Удар вокруг") {
    ability = new AreaStrike();
  } else if (name == "Дальний удар") {
    ability = new RangedStrike();
  } else if (name == "Лечение") {
    ability = new Heal();
  } else if (name == "Телепортация") {
    ability = new Teleportation();
  } else {
    throw std::runtime_error("Неизвестная способность: " + name);
  }

  for (int i = 0; i < upgrade_level; ++i) {
    ability->upgrade();
  }
  return ability;
}

Status* SaveManager::create_status(const std::string& name,
                                   int duration) const {
  if (name == "Щит") return new Shield(duration);
  if (name == "Горение") return new Burning(duration);
  if (name == "Замедление") return new Slowdown(duration);
  if (name == "Перегрузка") return new Overload(duration);
  if (name == "Зелье лечения") return new HealthPotion();
  if (name == "Зелье энергии") return new EnergyPotion();
  if (name == "Буст атаки") return new AttackBoost();
  throw std::runtime_error("Неизвестный статус/предмет: " + name);
}

void SaveManager::save_game(const std::string& filename, GameModeType mode,
                            int current_level,
                            const DifficultySettings& difficulty,
                            const GameController& controller) const {
  std::ofstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Не удалось открыть файл для сохранения: " +
                             filename);
  }

  const GameField& field = controller.get_field();
  file << kSaveHeader << "\n";
  file << mode_to_string(mode) << " " << current_level << " "
       << controller.get_initial_enemy_count() << "\n";
  file << field.get_width() << " " << field.get_height() << "\n";

  const std::set<GameModifier>& mods = difficulty.get_modifiers();
  file << static_cast<int>(difficulty.get_difficulty()) << " " << mods.size();
  for (GameModifier m : mods) {
    file << " " << static_cast<int>(m);
  }
  file << "\n";

  save_field(file, field);
  save_factories(file, controller.get_factories());
  save_robots(file, controller.get_robots());

  if (!file.good()) {
    throw std::runtime_error("Ошибка записи данных при сохранении игры");
  }
}

void SaveManager::save_field(std::ofstream& file,
                             const GameField& field) const {
  for (int y = 0; y < field.get_height(); ++y) {
    for (int x = 0; x < field.get_width(); ++x) {
      const Cell& cell = field.get_cell(x, y);
      const std::vector<Status*>& statuses = cell.get_statuses();
      file << cell.is_passable() << " " << cell.get_passability_cost() << " "
           << field.is_known(x, y) << " " << statuses.size() << "\n";
      for (const Status* st : statuses) {
        file << st->get_name() << "|" << st->get_duration() << "\n";
      }
    }
  }
}

void SaveManager::save_factories(std::ofstream& file,
                                 const std::vector<Factory*>& factories) const {
  file << factories.size() << "\n";
  for (const Factory* f : factories) {
    file << f->get_x() << " " << f->get_y() << " " << f->get_cooldown() << " "
         << f->get_turn_counter() << " " << f->get_enemy_health() << " "
         << f->get_enemy_attack() << " " << f->get_enemy_max_energy() << " "
         << f->get_enemy_xp() << "\n";
  }
}

void SaveManager::save_robots(std::ofstream& file,
                              const std::vector<Robot*>& robots) const {
  file << robots.size() << "\n";
  for (const Robot* r : robots) {
    file << r->is_player() << " " << r->is_enemy() << " " << r->get_x() << " "
         << r->get_y() << " " << r->get_health() << " " << r->get_max_health()
         << " " << r->get_attack() << " " << r->get_energy() << " "
         << r->get_max_energy() << " " << r->get_xp() << " "
         << r->get_xp_to_next_rank() << " " << r->get_rank() << " "
         << r->get_speed() << " " << r->get_visibility() << " "
         << r->get_attack_boost() << "\n";

    file << r->get_ability_count() << "\n";
    for (int i = 0; i < r->get_ability_count(); ++i) {
      const Ability* ab = r->get_ability(i);
      file << ab->get_name() << "|" << ab->get_upgrade_level() << "\n";
    }

    const std::vector<Status*>& r_statuses = r->get_statuses();
    file << r_statuses.size() << "\n";
    for (const Status* st : r_statuses) {
      file << st->get_name() << "|" << st->get_duration() << "\n";
    }
  }
}

GameModeType SaveManager::peek_save_mode(const std::string& filename) const {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Файл сохранения '" + filename + "' не найден");
  }
  std::string header, mode_str;
  if (!(file >> header >> mode_str) || header != kSaveHeader) {
    throw std::runtime_error("Повреждённый или неверный файл сохранения");
  }
  return string_to_mode(mode_str);
}

void SaveManager::load_game(const std::string& filename,
                            GameModeType expected_mode, int& out_level,
                            DifficultySettings& out_difficulty,
                            GameController& target_controller) const {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Файл сохранения '" + filename + "' не найден");
  }

  std::string header, mode_str;
  int level = 0, initial_enemies = 0, width = 0, height = 0;
  if (!(file >> header >> mode_str >> level >> initial_enemies >> width >>
        height) ||
      header != kSaveHeader) {
    throw std::runtime_error("Ошибка заголовка или параметров сохранения");
  }

  if (string_to_mode(mode_str) != expected_mode) {
    throw std::runtime_error("Несовпадение режима игры в сохранении");
  }
  if (level < 1 || initial_enemies < 0) {
    throw std::runtime_error("Некорректные значения уровня или числа врагов");
  }

  int diff_val = 0;
  size_t mod_count = 0;
  if (!(file >> diff_val >> mod_count) || diff_val < 0 || diff_val > 2 ||
      mod_count > 4) {
    throw std::runtime_error("Ошибка чтения настроек сложности из сохранения");
  }

  std::set<GameModifier> loaded_mods;
  for (size_t i = 0; i < mod_count; ++i) {
    int m_val = 0;
    if (!(file >> m_val) || m_val < 0 || m_val > 3) {
      throw std::runtime_error("Некорректный модификатор в сохранении");
    }
    loaded_mods.insert(static_cast<GameModifier>(m_val));
  }

  DifficultySettings temp_difficulty;
  temp_difficulty.set_state(static_cast<GameDifficulty>(diff_val), loaded_mods);

  GameController temp_controller(width, height);
  temp_controller.set_initial_enemy_count(initial_enemies);

  load_field(file, temp_controller.get_field_mutable());
  load_factories(file, temp_controller);
  load_robots(file, temp_controller);

  temp_controller.set_enemy_multiplier(
      temp_difficulty.get_enemy_stat_multiplier());

  out_level = level;
  out_difficulty = temp_difficulty;
  target_controller.swap_state(temp_controller);
}

void SaveManager::parse_named_int(std::ifstream& file, std::string& out_name,
                                  int& out_val) const {
  std::string line;
  if (!std::getline(file, line)) {
    throw std::runtime_error("Неожиданный конец файла при чтении записи");
  }
  if (!line.empty() && line.back() == '\r') {
    line.pop_back();
  }
  size_t sep = line.find('|');
  if (sep == std::string::npos) {
    throw std::runtime_error("Повреждённая запись формата имя|число");
  }
  out_name = line.substr(0, sep);
  out_val = std::stoi(line.substr(sep + 1));
}

void SaveManager::load_field(std::ifstream& file, GameField& field) const {
  for (int y = 0; y < field.get_height(); ++y) {
    for (int x = 0; x < field.get_width(); ++x) {
      bool passable = false, known = false;
      int cost = 1;
      size_t status_count = 0;
      if (!(file >> passable >> cost >> known >> status_count)) {
        throw std::runtime_error("Ошибка чтения данных клетки поля");
      }

      field.set_cell_passable(x, y, passable);
      if (passable) field.set_passability_cost(x, y, cost);
      field.set_cell_known(x, y, known);

      std::string dummy;
      std::getline(file, dummy);
      for (size_t s = 0; s < status_count; ++s) {
        std::string st_name;
        int st_dur = 0;
        parse_named_int(file, st_name, st_dur);
        field.add_status_to_cell(x, y, create_status(st_name, st_dur));
      }
    }
  }
}

void SaveManager::load_factories(std::ifstream& file,
                                 GameController& controller) const {
  size_t factory_count = 0;
  if (!(file >> factory_count)) {
    throw std::runtime_error("Ошибка чтения количества заводов");
  }
  for (size_t i = 0; i < factory_count; ++i) {
    int fx, fy, cooldown, turn_cnt, e_hp, e_atk, e_en, e_xp;
    if (!(file >> fx >> fy >> cooldown >> turn_cnt >> e_hp >> e_atk >> e_en >>
          e_xp)) {
      throw std::runtime_error("Ошибка чтения параметров завода");
    }

    for (int dy = 0; dy < 2; ++dy) {
      for (int dx = 0; dx < 2; ++dx) {
        if (controller.get_field().is_valid_coordinate(fx + dx, fy + dy)) {
          controller.get_field_mutable().set_cell_passable(fx + dx, fy + dy,
                                                           true);
        }
      }
    }

    Factory* factory = new Factory(fx, fy, cooldown, e_hp, e_atk, e_en, e_xp);
    try {
      factory->set_turn_counter(turn_cnt);
      controller.add_factory(factory);
    } catch (...) {
      delete factory;
      throw;
    }
  }
}

void SaveManager::load_robots(std::ifstream& file,
                              GameController& controller) const {
  size_t robot_count = 0;
  if (!(file >> robot_count)) {
    throw std::runtime_error("Ошибка чтения количества роботов");
  }

  int player_count = 0;
  for (size_t i = 0; i < robot_count; ++i) {
    bool is_pl, is_en;
    int rx, ry, hp, max_hp, atk, en, max_en, xp, xp_next, rank, spd, vis, boost;
    if (!(file >> is_pl >> is_en >> rx >> ry >> hp >> max_hp >> atk >> en >>
          max_en >> xp >> xp_next >> rank >> spd >> vis >> boost)) {
      throw std::runtime_error("Ошибка чтения характеристик робота");
    }
    if (is_pl && is_en) {
      throw std::runtime_error(
          "Робот не может быть одновременно игроком и врагом");
    }
    if (is_pl) player_count++;

    Robot* robot =
        new Robot(max_hp, atk, max_en, xp_next, is_en, is_pl, rx, ry, spd, vis);
    try {
      robot->restore_state(hp, en, xp, xp_next, rank, boost);

      size_t ab_count = 0;
      if (!(file >> ab_count)) {
        throw std::runtime_error("Ошибка чтения количества способностей");
      }
      std::string dummy;
      std::getline(file, dummy);

      for (size_t a = 0; a < ab_count; ++a) {
        std::string ab_name;
        int ab_lvl = 0;
        parse_named_int(file, ab_name, ab_lvl);
        robot->add_ability(create_ability(ab_name, ab_lvl));
      }

      size_t st_count = 0;
      if (!(file >> st_count)) {
        throw std::runtime_error("Ошибка чтения количества статусов робота");
      }
      std::getline(file, dummy);

      for (size_t s = 0; s < st_count; ++s) {
        std::string st_name;
        int st_dur = 0;
        parse_named_int(file, st_name, st_dur);
        robot->add_status(create_status(st_name, st_dur));
      }

      controller.add_robot(robot);
    } catch (...) {
      delete robot;
      throw;
    }
  }

  if (player_count != 1) {
    throw std::runtime_error(
        "В сохранении должен присутствовать ровно один игрок");
  }
}
