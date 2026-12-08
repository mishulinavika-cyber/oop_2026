#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <stdexcept>
#include <string>

#include "AreaStrike.h"
#include "AttackBoost.h"
#include "Burning.h"
#include "DefaultVisualStyle.h"
#include "DifficultySettings.h"
#include "EndlessLevelGenerator.h"
#include "FileVisualStyle.h"
#include "FixedLevelGenerator.h"
#include "Game.h"
#include "Heal.h"
#include "HealthPotion.h"
#include "InputHandler.h"
#include "Overload.h"
#include "RandomLevelGenerator.h"
#include "RangedStrike.h"
#include "Renderer.h"
#include "SaveManager.h"
#include "Shield.h"
#include "Slowdown.h"
#include "Teleportation.h"

template <typename Func>
void expect_throw(Func fn, const std::string& msg) {
  bool threw = false;
  try {
    fn();
  } catch (const std::exception&) {
    threw = true;
  }
  if (!threw) {
    std::cerr << "\n[FAIL] Ожидалось исключение: " << msg << "\n";
    assert(false);
  }
}

void test_fixed_level_generator() {
  std::cout << "1/12 Фиксированные уровни: загрузка, границы и ошибки файла ";

  Game<FixedLevelGenerator> game("levels.txt");
  assert(game.get_current_level() == 1);
  assert(game.get_field().get_width() == 5);
  assert(game.get_field().get_height() == 5);
  assert(!game.get_field().is_passable(2, 2));
  assert(game.get_field().get_cell_passability_cost(0, 2) == 3);

  assert(game.next_level() == true);
  assert(game.get_current_level() == 2);
  assert(game.get_field().get_width() == 7);

  assert(game.next_level() == true);
  assert(game.get_current_level() == 3);
  assert(game.next_level() == false);

  expect_throw([]() { Game<FixedLevelGenerator> bad("no_levels_file.txt"); },
               "Несуществующий файл уровней");

  const std::string bad_lvl = "test_bad_levels.txt";
  {
    std::ofstream out(bad_lvl);
    out << "[LEVEL 1]\n100 100 1 0 0 0 0\n1 1\n3 3 E 50 5 40 80 Heal\n";
  }
  expect_throw([&]() { Game<FixedLevelGenerator> bad(bad_lvl); },
               "Невалидный размер поля в levels.txt");
  std::remove(bad_lvl.c_str());

  std::cout << "OK\n";
}

void test_random_and_endless_generators() {
  std::cout << "2/12 Случайный и бесконечный генераторы (шаблоны) ";

  Game<RandomLevelGenerator<3>> rnd(10, 10);
  assert(rnd.get_current_level() == 1);
  assert(rnd.next_level() == true);
  assert(rnd.next_level() == true);
  assert(rnd.next_level() == false);

  expect_throw([]() { RandomLevelGenerator<0> bad_gen(10, 10); },
               "MaxLevels <= 0 в RandomLevelGenerator");

  Game<EndlessLevelGenerator> end(10, 10);
  int start_w = end.get_field().get_width();
  for (int i = 1; i <= 4; ++i) {
    assert(end.next_level() == true);
  }
  assert(end.get_current_level() == 5);
  assert(end.get_field().get_width() > start_w);

  std::cout << "OK\n";
}

void test_input_handler_all_errors() {
  std::cout << "3/12 Настройка управления: валидный конфиг и все 6 ошибок ";

  const std::string cfg = "test_controls.txt";
  {
    std::ofstream out(cfg);
    out << "# Комментарий\n\n"
        << "UP I\nDOWN k\nLEFT j\nRIGHT l\n"
        << "ABILITY u\nINVENTORY o\nDISPLAY p\n"
        << "SAVE z\nLOAD x\nQUIT m\n";
  }
  InputHandler ok(cfg);
  assert(ok.get_load_status() == ControlLoadStatus::SUCCESS);
  assert(ok.get_up_key() == 'i');
  assert(ok.get_load_key() == 'x');

  InputHandler missing("absent_controls.txt");
  assert(missing.get_load_status() == ControlLoadStatus::FILE_NOT_FOUND);
  assert(missing.get_up_key() == 'w');

  {
    std::ofstream out(cfg);
    out << "UP ww\n";
  }
  assert(InputHandler(cfg).get_load_status() ==
         ControlLoadStatus::INVALID_FORMAT);

  {
    std::ofstream out(cfg);
    out << "UP 1\n";
  }
  assert(InputHandler(cfg).get_load_status() ==
         ControlLoadStatus::INVALID_CHAR);

  {
    std::ofstream out(cfg);
    out << "UP w\nDOWN W\n";
  }
  assert(InputHandler(cfg).get_load_status() ==
         ControlLoadStatus::DUPLICATE_OR_CONFLICT);

  {
    std::ofstream out(cfg);
    out << "JUMP j\n";
  }
  assert(InputHandler(cfg).get_load_status() ==
         ControlLoadStatus::UNKNOWN_COMMAND);

  {
    std::ofstream out(cfg);
    out << "UP i\n";
  }
  InputHandler inc(cfg);
  assert(inc.get_load_status() == ControlLoadStatus::INCOMPLETE_CONFIG);
  assert(inc.get_up_key() == 'w');

  std::remove(cfg.c_str());
  std::cout << "OK\n";
}

void test_save_load_full_state() {
  std::cout
      << "4/12 Сохранение/загрузка: роботы, способности, статусы, инвентарь ";

  const std::string save_file = "test_full_save.txt";
  Game<FixedLevelGenerator> g1("levels.txt");
  g1.set_difficulty(GameDifficulty::HARD);

  Robot* p1 = g1.get_player();
  Ability* heal = new Heal();
  heal->upgrade();
  p1->add_ability(heal);
  p1->add_ability(new RangedStrike());
  p1->take_damage(25);
  p1->deduct_energy(15);
  p1->gain_xp(40);
  p1->add_status(new Shield(15));
  p1->add_status(new HealthPotion(20));
  g1.get_field_mutable().add_status_to_cell(1, 2, new Burning(2, 5));

  g1.save_to_file(save_file, GameModeType::FIXED);

  Game<FixedLevelGenerator> g2("levels.txt");
  g2.load_from_file(save_file, GameModeType::FIXED);
  Robot* p2 = g2.get_player();

  assert(p2->get_health() == 75);
  assert(p2->get_energy() == 35);
  assert(p2->get_xp() == 40);
  assert(p2->get_ability_count() == 2);
  assert(p2->get_ability(0)->get_upgrade_level() == 1);
  assert(p2->has_status("Щит"));
  assert(p2->get_item_count() == 1);
  assert(g2.get_field().get_cell(1, 2).get_status_count() > 0);
  assert(g2.get_difficulty_settings().get_difficulty() == GameDifficulty::HARD);

  std::remove(save_file.c_str());
  std::cout << "OK\n";
}

void test_save_load_exceptions_and_raii() {
  std::cout << "5/12 Исключения сохранения/загрузки ";

  const std::string save_file = "test_raii_save.txt";
  Game<FixedLevelGenerator> game("levels.txt");
  game.get_player()->take_damage(10);
  int expected_hp = game.get_player()->get_health();
  game.save_to_file(save_file, GameModeType::FIXED);

  expect_throw([&]() { game.load_from_file(save_file, GameModeType::RANDOM); },
               "Несовпадение режима игры");
  assert(game.get_player()->get_health() == expected_hp);

  {
    std::ofstream broken(save_file);
    broken << "ROBO_ARENA_SAVE_V1\nFIXED 1 1\n5 5\n0 0\n";
  }
  expect_throw([&]() { game.load_from_file(save_file, GameModeType::FIXED); },
               "Обрыв файла сохранения");
  assert(game.get_player() != nullptr);
  assert(game.get_player()->get_health() == expected_hp);

  expect_throw(
      [&]() {
        game.load_from_file("no_such_save_999.txt", GameModeType::FIXED);
      },
      "Отсутствующий файл сохранения");

  std::remove(save_file.c_str());
  std::cout << "OK\n";
}

void test_visual_styles_and_errors() {
  std::cout << "6/12 Стили визуализации: цвета, режимы, ошибки и откат ";

  DefaultVisualStyle def;
  assert(def.get_load_status() == VisualLoadStatus::SUCCESS);
  assert(def.get_styled_token(DisplayMode::NORMAL, VisualEntity::PLAYER, 2) ==
         "P ");
  assert(def.get_styled_token(DisplayMode::ENEMY_HIGHLIGHT, VisualEntity::ENEMY,
                              2) == "\033[31mE \033[0m");

  const std::string vfile = "test_visual_cfg.txt";
  {
    std::ofstream out(vfile);
    out << "# Комментарий\nNORMAL PLAYER @ green\n";
  }
  FileVisualStyle ok_vis(vfile);
  assert(ok_vis.get_load_status() == VisualLoadStatus::SUCCESS);
  assert(ok_vis.get_styled_token(DisplayMode::NORMAL, VisualEntity::PLAYER,
                                 2) == "\033[32m@ \033[0m");

  {
    std::ofstream out(vfile);
    out << "NORMAL PLAYER @ rainbow\n";
  }
  FileVisualStyle bad_color(vfile);
  assert(bad_color.get_load_status() == VisualLoadStatus::UNKNOWN_COLOR);
  assert(bad_color.get_styled_token(DisplayMode::NORMAL, VisualEntity::PLAYER,
                                    2) == "P ");

  {
    std::ofstream out(vfile);
    out << "NORMAL DRAGON D red\n";
  }
  assert(FileVisualStyle(vfile).get_load_status() ==
         VisualLoadStatus::UNKNOWN_ENTITY);

  {
    std::ofstream out(vfile);
    out << "SUPER_MODE PLAYER @ red\n";
  }
  assert(FileVisualStyle(vfile).get_load_status() ==
         VisualLoadStatus::UNKNOWN_MODE);

  std::remove(vfile.c_str());
  std::cout << "OK\n";
}

void apply_modifier_to_save(const std::string& save_file, int mod_code) {
  std::ifstream in(save_file);
  std::string content((std::istreambuf_iterator<char>(in)),
                      std::istreambuf_iterator<char>());
  in.close();
  size_t pos = content.find("\n0 0\n");
  assert(pos != std::string::npos);
  content.replace(pos, 5, "\n2 1 " + std::to_string(mod_code) + "\n");
  std::ofstream out(save_file);
  out << content;
}

void test_difficulty_scaling() {
  std::cout << "7/12 Сложность: масштабирование характеристик врагов ";

  Game<FixedLevelGenerator> easy_game("levels.txt");
  easy_game.set_difficulty(GameDifficulty::EASY);
  int easy_enemy_hp = 0;
  for (Robot* r : easy_game.get_robots()) {
    if (r->is_enemy()) easy_enemy_hp = r->get_max_health();
  }
  assert(easy_enemy_hp == 40);

  Game<FixedLevelGenerator> hard_game("levels.txt");
  hard_game.set_difficulty(GameDifficulty::HARD);
  int hard_enemy_hp = 0;
  for (Robot* r : hard_game.get_robots()) {
    if (r->is_enemy()) hard_enemy_hp = r->get_max_health();
  }
  assert(hard_enemy_hp == 65);

  std::cout << "OK\n";
}

void test_modifier_one_ability_per_turn() {
  std::cout << "8/12 Модификатор: только 1 способность за ход ";

  const std::string save_file = "test_mod1.txt";
  Game<FixedLevelGenerator> base("levels.txt");
  base.save_to_file(save_file, GameModeType::FIXED);
  apply_modifier_to_save(save_file, 0);

  Game<FixedLevelGenerator> game("levels.txt");
  game.load_from_file(save_file, GameModeType::FIXED);
  assert(game.get_difficulty_settings().has_modifier(
      GameModifier::ONE_ABILITY_PER_TURN));

  Robot* p = game.get_player();
  p->add_ability(new Heal());
  p->take_damage(30);

  assert(game.use_player_ability() == AbilityResult::SUCCESS);
  assert(game.use_player_ability() == AbilityResult::OVERLOADED);

  game.computer_turn();
  assert(game.use_player_ability() == AbilityResult::SUCCESS);

  std::remove(save_file.c_str());
  std::cout << "OK\n";
}

void test_modifier_random_status_each_turn() {
  std::cout << "9/12 Модификатор: случайный статус каждый ход ";

  const std::string save_file = "test_mod2.txt";
  Game<FixedLevelGenerator> base("levels.txt");
  base.save_to_file(save_file, GameModeType::FIXED);
  apply_modifier_to_save(save_file, 1);

  Game<FixedLevelGenerator> game("levels.txt");
  game.load_from_file(save_file, GameModeType::FIXED);

  Robot* p = game.get_player();
  assert(p->get_statuses().empty());
  game.computer_turn();
  assert(!p->get_statuses().empty());

  std::remove(save_file.c_str());
  std::cout << "OK\n";
}

void test_modifier_keep_statuses_on_level_up() {
  std::cout << "10/12 Модификатор: сохранение статусов между уровнями ";

  const std::string save_file = "test_mod3.txt";
  Game<FixedLevelGenerator> base("levels.txt");
  base.save_to_file(save_file, GameModeType::FIXED);
  apply_modifier_to_save(save_file, 2);

  Game<FixedLevelGenerator> game("levels.txt");
  game.load_from_file(save_file, GameModeType::FIXED);

  Robot* p = game.get_player();
  p->add_status(new Shield(25));
  assert(p->has_status("Щит"));

  assert(game.next_level() == true);
  assert(game.get_current_level() == 2);
  assert(game.get_player()->has_status("Щит"));

  std::remove(save_file.c_str());
  std::cout << "OK\n";
}

void test_abilities_without_modifier() {
  std::cout << "11/12 Базовая механика: несколько способностей за один ход ";

  Game<FixedLevelGenerator> game("levels.txt");
  game.set_difficulty(GameDifficulty::EASY);

  Robot* p = game.get_player();
  p->add_ability(new Heal());
  p->take_damage(35);

  assert(game.use_player_ability() == AbilityResult::SUCCESS);
  assert(game.use_player_ability() == AbilityResult::SUCCESS);
  assert(p->get_health() == 100);

  std::cout << "OK\n";
}

void test_renderer_instantiations() {
  std::cout << "12/12 Шаблонные комбинации Renderer<Generator, VisualStyle> ";

  Renderer<FixedLevelGenerator, DefaultVisualStyle> r1;
  Renderer<FixedLevelGenerator, FileVisualStyle> r2;
  Renderer<RandomLevelGenerator<5>, DefaultVisualStyle> r3;
  Renderer<EndlessLevelGenerator, FileVisualStyle> r4;
  (void)r1;
  (void)r2;
  (void)r3;
  (void)r4;

  std::cout << "OK\n";
}

int main() {
  test_fixed_level_generator();
  test_random_and_endless_generators();
  test_input_handler_all_errors();
  test_save_load_full_state();
  test_save_load_exceptions_and_raii();
  test_visual_styles_and_errors();
  test_difficulty_scaling();
  test_modifier_one_ability_per_turn();
  test_modifier_random_status_each_turn();
  test_modifier_keep_statuses_on_level_up();
  test_abilities_without_modifier();
  test_renderer_instantiations();

  return 0;
}