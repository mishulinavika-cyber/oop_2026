#ifndef RENDERER_H
#define RENDERER_H

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

#include "Ability.h"
#include "Cell.h"
#include "DefaultVisualStyle.h"
#include "DisplayMode.h"
#include "Factory.h"
#include "GameField.h"
#include "InputHandler.h"
#include "Observer.h"
#include "Robot.h"

template <typename T>
class Game;

template <typename T, typename Style = DefaultVisualStyle>
class Renderer : public Observer<T> {
 private:
  DisplayMode display_mode_ = DisplayMode::NORMAL;
  const InputHandler* input_ = nullptr;
  Style visual_style_;

  const Robot* find_robot_at(const std::vector<Robot*>& robots, int x,
                             int y) const;
  bool is_factory_cell(const std::vector<Factory*>& factories, int x,
                       int y) const;

  std::string format_symbol(const std::string& symbol, int width) const;
  char to_upper(char ch) const;
  void print_controls_hint() const;

 public:
  Renderer() = default;

  void set_input_handler(const InputHandler* input) { input_ = input; }

  void update(const Game<T>& game) override;
  void render(const Game<T>& game) const;
  void print_hud(const Game<T>& game) const;
  void print_end_screen(const Game<T>& game) const;
  void print_start_screen() const;

  void show_level_up_menu(Robot* player, bool can_learn_new,
                          bool can_upgrade) const;
  void show_new_ability_menu(Robot* player) const;
  void show_upgrade_ability_menu(Robot* player) const;
  void show_ability_selection_menu(
      const std::vector<Ability*>& abilities) const;
  void show_no_ability_message(const Game<T>& game) const;
  void show_ability_start_menu() const;

  void switch_display_mode();
  DisplayMode get_display_mode() const;

  void show_inventory_menu(Robot* player) const;
  void show_ability_failure_message(const Game<T>& game,
                                    AbilityResult result) const;
  void show_message(const std::string& msg) const;
  void show_main_menu() const;
  void show_mode_menu() const;
  void show_visual_style_menu() const;
  void show_difficulty_menu() const;
};

template <typename T, typename Style>
DisplayMode Renderer<T, Style>::get_display_mode() const {
  return display_mode_;
}

template <typename T, typename Style>
char Renderer<T, Style>::to_upper(char ch) const {
  return static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
}

template <typename T, typename Style>
void Renderer<T, Style>::print_controls_hint() const {
  char up_l = input_ ? input_->get_up_key() : 'w';
  char down_l = input_ ? input_->get_down_key() : 's';
  char left_l = input_ ? input_->get_left_key() : 'a';
  char right_l = input_ ? input_->get_right_key() : 'd';
  char ab_l = input_ ? input_->get_ability_key() : 'e';
  char inv_l = input_ ? input_->get_inventory_key() : 'r';
  char disp_l = input_ ? input_->get_display_key() : 'v';
  char q_l = input_ ? input_->get_quit_key() : 'q';
  char sv_l = input_ ? input_->get_save_key() : 'f';
  char ld_l = input_ ? input_->get_load_key() : 't';

  std::cout << to_upper(up_l) << to_upper(left_l) << to_upper(down_l)
            << to_upper(right_l) << "/" << up_l << left_l << down_l << right_l
            << " - движение, " << ab_l << "/" << to_upper(ab_l)
            << " - способность, " << inv_l << "/" << to_upper(inv_l)
            << " - инвентарь, " << to_upper(disp_l) << "/" << disp_l
            << " - переключить режим, " << sv_l << "/" << to_upper(sv_l)
            << " - сохранить, " << ld_l << "/" << to_upper(ld_l)
            << " - загрузить, " << to_upper(q_l) << "/" << q_l << " - выход"
            << std::endl;
}

template <typename T, typename Style>
void Renderer<T, Style>::switch_display_mode() {
  switch (display_mode_) {
    case DisplayMode::NORMAL:
      display_mode_ = DisplayMode::ENEMY_HIGHLIGHT;
      break;
    case DisplayMode::ENEMY_HIGHLIGHT:
      display_mode_ = DisplayMode::IMPASSABLE_HIGHLIGHT;
      break;
    case DisplayMode::IMPASSABLE_HIGHLIGHT:
      display_mode_ = DisplayMode::STATUS_HIGHLIGHT;
      break;
    case DisplayMode::STATUS_HIGHLIGHT:
      display_mode_ = DisplayMode::NORMAL;
      break;
  }
}

template <typename T, typename Style>
void Renderer<T, Style>::update(const Game<T>& game) {
  std::cout << "\033[2J\033[1;1H";
  render(game);
  print_hud(game);
}

template <typename T, typename Style>
bool Renderer<T, Style>::is_factory_cell(const std::vector<Factory*>& factories,
                                         int x, int y) const {
  bool res = false;
  for (const Factory* factory : factories) {
    if (factory->is_factory_cell(x, y)) {
      res = true;
    }
  }
  return res;
}

template <typename T, typename Style>
const Robot* Renderer<T, Style>::find_robot_at(
    const std::vector<Robot*>& robots, int x, int y) const {
  const Robot* found = nullptr;
  for (const Robot* robot : robots) {
    if (robot->get_x() == x && robot->get_y() == y && found == nullptr) {
      found = robot;
    }
  }
  return found;
}

template <typename T, typename Style>
void Renderer<T, Style>::render(const Game<T>& game) const {
  const GameField& field = game.get_field();
  const std::vector<Robot*>& robots = game.get_robots();
  const std::vector<Factory*>& factories = game.get_factories();
  const Robot* player = game.get_player();
  int width = field.get_width();
  int height = field.get_height();
  int px = player ? player->get_x() : -1;
  int py = player ? player->get_y() : -1;
  int vis = player ? player->get_visibility() : 0;

  int max_coord = std::max(width, height) - 1;
  int cell_width = (max_coord >= 10) ? 3 : 2;

  std::cout << std::string(cell_width + 1, ' ');
  for (int x = 0; x < width; ++x) {
    std::cout << format_symbol(std::to_string(x), cell_width);
  }
  std::cout << "\n";

  std::cout << std::string(cell_width + 1, ' ');
  for (int x = 0; x < width; ++x) {
    std::cout << std::string(cell_width, '-');
  }
  std::cout << "\n";

  for (int y = 0; y < height; ++y) {
    std::cout << format_symbol(std::to_string(y), cell_width) << " ";

    for (int x = 0; x < width; ++x) {
      bool visible = field.is_visible_from(x, y, px, py, vis);
      bool known = field.is_known(x, y);
      bool factory_here = is_factory_cell(factories, x, y);

      if (visible) {
        const Robot* robot_here = find_robot_at(robots, x, y);
        if (robot_here != nullptr) {
          if (robot_here->is_enemy()) {
            std::cout << visual_style_.get_styled_token(
                display_mode_, VisualEntity::ENEMY, cell_width);
          } else if (robot_here->is_player()) {
            std::cout << visual_style_.get_styled_token(
                display_mode_, VisualEntity::PLAYER, cell_width);
          } else {
            std::cout << visual_style_.get_styled_token(
                display_mode_, VisualEntity::ALLY, cell_width);
          }
        } else if (factory_here) {
          std::cout << visual_style_.get_styled_token(
              display_mode_, VisualEntity::FACTORY, cell_width);
        } else if (field.is_passable(x, y)) {
          int cost = field.get_cell_passability_cost(x, y);
          const Cell& cell = field.get_cell(x, y);
          if (display_mode_ == DisplayMode::STATUS_HIGHLIGHT &&
              cell.get_status_count() > 0) {
            std::cout << visual_style_.get_styled_token(
                display_mode_, VisualEntity::STATUS, cell_width);
          } else if (cost == 1) {
            std::cout << visual_style_.get_styled_token(
                display_mode_, VisualEntity::PASSABLE, cell_width);
          } else {
            char cost_char = static_cast<char>('0' + cost);
            std::cout << visual_style_.get_custom_token(
                display_mode_, VisualEntity::PASSABLE, cost_char, cell_width);
          }
        } else {
          std::cout << visual_style_.get_styled_token(
              display_mode_, VisualEntity::IMPASSABLE, cell_width);
        }
      } else if (known && (!field.is_passable(x, y) || factory_here)) {
        VisualEntity hidden_ent =
            factory_here ? VisualEntity::FACTORY : VisualEntity::IMPASSABLE;
        std::cout << visual_style_.get_styled_token(display_mode_, hidden_ent,
                                                    cell_width);
      } else {
        std::cout << visual_style_.get_styled_token(
            display_mode_, VisualEntity::UNKNOWN, cell_width);
      }
    }
    std::cout << "\n";
  }
  std::cout << "\n";
}

template <typename T, typename Style>
void Renderer<T, Style>::print_hud(const Game<T>& game) const {
  const Robot* player = game.get_player();
  int player_hp = player ? player->get_health() : 0;
  int player_energy = player ? player->get_energy() : 0;
  int player_max_energy = player ? player->get_max_energy() : 0;
  int player_speed = player ? player->get_speed() : 0;
  int player_attack = player ? player->get_attack() : 0;
  int player_xp = player ? player->get_xp() : 0;
  int player_rank = player ? player->get_rank() : 0;
  int xp_to_next = player ? player->get_xp_to_next_rank() : 0;
  int initial_enemies = game.get_initial_enemy_count();
  int alive_enemies = game.get_alive_enemy_count();

  char disp_l = input_ ? input_->get_display_key() : 'v';
  char inv_l = input_ ? input_->get_inventory_key() : 'r';
  const DifficultySettings& diff = game.get_difficulty_settings();

  std::cout << "Ваше HP: " << player_hp << " ";
  std::cout << "Энергия: " << player_energy << "/" << player_max_energy << " ";
  std::cout << "Скорость: " << player_speed << " ";
  std::cout << "Атака: " << player_attack << std::endl;
  std::cout << "Ранг: " << player_rank << " | XP: " << player_xp << "/"
            << xp_to_next << std::endl;
  std::cout << "Сложность: " << diff.get_difficulty_name();
  std::vector<std::string> mods = diff.get_modifier_descriptions();
  if (!mods.empty()) {
    std::cout << " | Модификаторы: ";
    for (size_t i = 0; i < mods.size(); ++i) {
      std::cout << mods[i] << (i + 1 < mods.size() ? "; " : "");
    }
  }
  std::cout << std::endl;
  std::cout << "Врагов осталось: " << alive_enemies << " из " << initial_enemies
            << std::endl;

  std::cout << "Режим отображения: ";
  switch (display_mode_) {
    case DisplayMode::NORMAL:
      std::cout << "Стандартный";
      break;
    case DisplayMode::ENEMY_HIGHLIGHT:
      std::cout << "Подсветка врагов";
      break;
    case DisplayMode::IMPASSABLE_HIGHLIGHT:
      std::cout << "Подсветка непроходимых";
      break;
    case DisplayMode::STATUS_HIGHLIGHT:
      std::cout << "Подсветка статусов";
      break;
  }

  std::cout << " (" << disp_l << "/" << to_upper(disp_l) << " - переключить)"
            << std::endl;

  if (player != nullptr && player->get_ability_count() > 0) {
    std::cout << "Способности: ";
    for (int i = 0; i < player->get_ability_count(); ++i) {
      Ability* ability = player->get_ability(i);
      std::cout << ability->get_name() << " (" << ability->get_energy_cost()
                << " эн.)";
      if (i < player->get_ability_count() - 1) {
        std::cout << ", ";
      }
    }
    std::cout << std::endl;
  }

  if (player != nullptr && player->get_item_count() > 0) {
    std::cout << "Инвентарь: ";
    bool first = true;
    for (const Status* s : player->get_statuses()) {
      if (s->is_item()) {
        if (!first) std::cout << ", ";
        std::cout << s->get_name();
        first = false;
      }
    }
    std::cout << " (" << inv_l << "/" << to_upper(inv_l)
              << " - использовать)\n";
  }

  if (player != nullptr) {
    if (player->has_status("Щит")) std::cout << "[Щит активен] ";
    if (player->has_status("Горение")) std::cout << "[Горение] ";
    if (player->has_status("Замедление")) std::cout << "[Замедлен] ";
    if (player->has_status("Перегрузка")) std::cout << "[Перегружен] ";
    std::cout << std::endl;
  }

  print_controls_hint();
}

template <typename T, typename Style>
void Renderer<T, Style>::print_end_screen(const Game<T>& game) const {
  std::cout << "\033[2J\033[1;1H";
  std::cout << "Игра окончена!" << std::endl;
  if (game.is_player_dead()) {
    std::cout << "Вы проиграли! Вас уничтожили." << std::endl;
  } else if (game.is_level_completed()) {
    std::cout << "Поздравляем! Вы уничтожили всех врагов и прошли уровень!"
              << std::endl;
  } else {
    std::cout << "Вы вышли в главное меню." << std::endl;
  }
}

template <typename T, typename Style>
void Renderer<T, Style>::print_start_screen() const {
  if (visual_style_.get_load_status() != VisualLoadStatus::SUCCESS) {
    std::cout << "[Внимание] Ошибка загрузки файла визуализации. Используется "
                 "стандартная визуализация."
              << std::endl;
  }

  if (input_ != nullptr) {
    switch (input_->get_load_status()) {
      case ControlLoadStatus::SUCCESS:
        std::cout << "Настройки управления успешно загружены из файла."
                  << std::endl;
        break;
      case ControlLoadStatus::FILE_NOT_FOUND:
        std::cout << "[Внимание] Файл управления не найден. Используется "
                     "управление по умолчанию."
                  << std::endl;
        break;
      case ControlLoadStatus::INVALID_FORMAT:
        std::cout << "[Внимание] Ошибка формата файла управления. "
                     "Используется управление по умолчанию."
                  << std::endl;
        break;
      case ControlLoadStatus::INVALID_CHAR:
        std::cout << "[Внимание] Недопустимые символы в файле управления. "
                     "Используется управление по умолчанию."
                  << std::endl;
        break;
      case ControlLoadStatus::DUPLICATE_OR_CONFLICT:
        std::cout << "[Внимание] Конфликт или дублирование клавиш. "
                     "Используется управление по умолчанию."
                  << std::endl;
        break;
      case ControlLoadStatus::UNKNOWN_COMMAND:
        std::cout << "[Внимание] Неизвестная команда в файле управления. "
                     "Используется управление по умолчанию."
                  << std::endl;
        break;
      case ControlLoadStatus::INCOMPLETE_CONFIG:
        std::cout << "[Внимание] В файле заданы не все команды. "
                     "Используется управление по умолчанию."
                  << std::endl;
        break;
    }

    std::cout << "Управление: ";
    print_controls_hint();
  }
  std::cout << "Нажмите любую клавишу для начала" << std::endl;
}

template <typename T, typename Style>
void Renderer<T, Style>::show_visual_style_menu() const {
  std::cout << "\nВЫБОР ВИЗУАЛИЗАЦИИ" << std::endl;
  std::cout << "1. Стандартная визуализация" << std::endl;
  std::cout << "2. Настраиваемая из файла (visual.txt)" << std::endl;
}

template <typename T, typename Style>
void Renderer<T, Style>::show_level_up_menu(Robot* player, bool can_learn_new,
                                            bool can_upgrade) const {
  if (player == nullptr) return;

  std::cout << "\n\033[2J\033[1;1H";
  std::cout << "ПОВЫШЕНИЕ РАНГА!" << std::endl;
  std::cout << "Ваш ранг: " << player->get_rank() << std::endl;

  if (can_learn_new && can_upgrade) {
    std::cout << "\nВыберите действие:" << std::endl;
    std::cout << "1. Получить новую способность" << std::endl;
    std::cout << "2. Улучшить существующую способность" << std::endl;
    std::cout << "Ваш выбор (1-2): ";
  } else if (can_learn_new) {
    std::cout << "\nУлучшение способностей отключено. Выбор новой:"
              << std::endl;
  } else {
    std::cout << "\nВсе способности уже получены! Переход к улучшению:"
              << std::endl;
  }
}

template <typename T, typename Style>
void Renderer<T, Style>::show_new_ability_menu(Robot* player) const {
  if (player == nullptr) return;

  std::cout << "\nНОВЫЕ СПОСОБНОСТИ" << std::endl;

  bool has_area = player->has_ability("Удар вокруг");
  bool has_ranged = player->has_ability("Дальний удар");
  bool has_heal = player->has_ability("Лечение");
  bool has_teleport = player->has_ability("Телепортация");

  int choice = 1;
  if (!has_area) {
    std::cout << choice << ". Удар вокруг (15 урона всем врагам рядом)"
              << std::endl;
    choice++;
  }
  if (!has_ranged) {
    std::cout << choice << ". Дальний удар (20 урона цели в радиусе 3)"
              << std::endl;
    choice++;
  }
  if (!has_heal) {
    std::cout << choice << ". Лечение (восстанавливает 20 HP)" << std::endl;
    choice++;
  }
  if (!has_teleport) {
    std::cout << choice << ". Телепортация (перемещение на 5 клеток)"
              << std::endl;
    choice++;
  }
  std::cout << "Выберите способность (1-" << (choice - 1) << "): ";
}

template <typename T, typename Style>
void Renderer<T, Style>::show_ability_start_menu() const {
  std::cout << "\nВЫБОР НАЧАЛЬНОЙ СПОСОБНОСТИ" << std::endl;
  std::cout << "1. Удар вокруг (15 урона всем врагам рядом, 15 энергии)"
            << std::endl;
  std::cout << "2. Дальний удар (20 урона одной цели в радиусе 3, 10 энергии)"
            << std::endl;
  std::cout << "3. Лечение (восстанавливает 20 HP, 10 энергии)" << std::endl;
  std::cout
      << "4. Телепортация (перемещение на расстояние до 5 клеток, 20 энергии)"
      << std::endl;
}

template <typename T, typename Style>
void Renderer<T, Style>::show_upgrade_ability_menu(Robot* player) const {
  if (player == nullptr) return;
  std::cout << "\nУЛУЧШЕНИЕ СПОСОБНОСТЕЙ" << std::endl;
  for (int i = 0; i < player->get_ability_count(); ++i) {
    Ability* ability = player->get_ability(i);
    std::cout << (i + 1) << ". " << ability->get_name() << " ("
              << ability->get_upgrade_description() << ")" << std::endl;
  }
  std::cout << "Выберите способность для улучшения (1-"
            << player->get_ability_count() << "): ";
}

template <typename T, typename Style>
void Renderer<T, Style>::show_ability_selection_menu(
    const std::vector<Ability*>& abilities) const {
  std::cout << "\nВЫБОР СПОСОБНОСТИ" << std::endl;
  for (size_t i = 0; i < abilities.size(); ++i) {
    std::cout << (i + 1) << ". " << abilities[i]->get_name()
              << " (стоимость: " << abilities[i]->get_energy_cost()
              << " энергии)" << std::endl;
  }
  std::cout << "Выберите способность (1-" << abilities.size() << "): ";
}

template <typename T, typename Style>
void Renderer<T, Style>::show_no_ability_message(const Game<T>& game) const {
  std::cout << "\033[2J\033[1;1H";
  render(game);
  print_hud(game);
  std::cout << ">>> У вас нет способности! <<<" << std::endl;
  std::cout << "Нажмите любую клавишу для продолжения" << std::endl;
}

template <typename T, typename Style>
void Renderer<T, Style>::show_inventory_menu(Robot* player) const {
  if (!player || player->get_item_count() == 0) {
    std::cout << "\nУ вас нет предметов в инвентаре!" << std::endl;
    std::cout << "Нажмите любую клавишу для продолжения" << std::endl;
    return;
  }
  std::cout << "\nИНВЕНТАРЬ" << std::endl;
  std::cout << "Введите номер предмета, чтобы использовать его," << std::endl;
  std::cout << "или 0, чтобы отменить действие и вернуться в игру."
            << std::endl;
  int display_num = 1;
  for (size_t i = 0; i < player->get_statuses().size(); ++i) {
    if (player->get_statuses()[i]->is_item()) {
      std::cout << display_num << ". " << player->get_statuses()[i]->get_name()
                << std::endl;
      display_num++;
    }
  }
  std::cout << "0. Отмена" << std::endl;
  std::cout << "Ваш выбор (0-" << (display_num - 1) << "): ";
}

template <typename T, typename Style>
void Renderer<T, Style>::show_ability_failure_message(
    const Game<T>& game, AbilityResult result) const {
  std::cout << "\033[2J\033[1;1H";
  render(game);
  print_hud(game);
  std::string reason;
  switch (result) {
    case AbilityResult::NOT_ENOUGH_ENERGY:
      reason = "Недостаточно энергии!";
      break;
    case AbilityResult::OUT_OF_RANGE:
      reason = "Цель слишком далеко!";
      break;
    case AbilityResult::IMPASSABLE_CELL:
      reason = "Нельзя переместиться на эту клетку (стена)!";
      break;
    case AbilityResult::CELL_OCCUPIED:
      reason = "На этой клетке уже стоит робот!";
      break;
    case AbilityResult::INVALID_TARGET:
      reason = "Некорректная цель!";
      break;
    case AbilityResult::OVERLOADED:
      reason = "Вы перегружены! Способность недоступна!";
      break;
    default:
      reason = "Способность не сработала!";
      break;
  }
  std::cout << ">>> " << reason << " <<<" << std::endl;
  std::cout << "Нажмите любую клавишу для продолжения" << std::endl;
}

template <typename T, typename Style>
std::string Renderer<T, Style>::format_symbol(const std::string& symbol,
                                              int width) const {
  std::string result = symbol;
  while (static_cast<int>(result.length()) < width) {
    result += " ";
  }
  return result;
}

template <typename T, typename Style>
void Renderer<T, Style>::show_message(const std::string& msg) const {
  std::cout << msg << std::endl;
}

template <typename T, typename Style>
void Renderer<T, Style>::show_main_menu() const {
  std::cout << "\n    РОБО-АРЕНА    " << std::endl;
  std::cout << "1. Новая игра" << std::endl;
  std::cout << "2. Загрузить игру" << std::endl;
  std::cout << "3. Выход из программы" << std::endl;
}

template <typename T, typename Style>
void Renderer<T, Style>::show_mode_menu() const {
  std::cout << "\nВЫБОР РЕЖИМА ИГРЫ" << std::endl;
  std::cout << "1. Фиксированные уровни (из файла levels.txt)" << std::endl;
  std::cout << "2. Случайные уровни (5 уровней, сложность растёт)" << std::endl;
  std::cout << "3. Бесконечный режим (до поражения)" << std::endl;
}

template <typename T, typename Style>
void Renderer<T, Style>::show_difficulty_menu() const {
  std::cout << "\nВЫБОР СЛОЖНОСТИ ИГРЫ" << std::endl;
  std::cout << "1. Лёгкая (враги слабее, без модификаторов)" << std::endl;
  std::cout << "2. Нормальная (стандартные враги, 1 случайный модификатор)"
            << std::endl;
  std::cout << "3. Сложная (усиленные враги, 2 случайных модификатора)"
            << std::endl;
}

#endif