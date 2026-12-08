#include "LevelGenerator.h"

#include <cmath>
#include <cstdlib>
#include <vector>

#include "Factory.h"
#include "Heal.h"
#include "Robot.h"
#include "Teleportation.h"


void LevelGenerator::place_or_reset_player(GameController& controller, int x,
                                           int y) {
  Robot* player = nullptr;
  const std::vector<Robot*>& robots = controller.get_robots();
  for (size_t i = 0; i < robots.size() && player == nullptr; ++i) {
    if (robots[i]->is_player()) {
      player = robots[i];
    }
  }

  if (player == nullptr) {
    player = new Robot(100, 20, 50, 100, false, true, x, y, 3, 3);
    controller.add_robot(player);
  } else {
    player->set_position(x, y);
  }
}

void LevelGenerator::generate_procedural_level(
    GameController& controller, const ProceduralLevelConfig& cfg) {
  int width = (cfg.width > 25) ? 25 : cfg.width;
  int height = (cfg.height > 40) ? 40 : cfg.height;

  controller.get_field_mutable() = GameField(width, height);
  place_or_reset_player(controller, 2, 2);

  int wall_count = (width * height) / cfg.wall_divisor;
  for (int i = 0; i < wall_count; ++i) {
    int wx = rand() % width;
    int wy = rand() % height;

    if (std::abs(wx - 2) > 1 || std::abs(wy - 2) > 1) {
      controller.get_field_mutable().set_cell_passable(wx, wy, false);
    }
  }

  int difficult_count = (width * height) / cfg.difficult_divisor;
  for (int i = 0; i < difficult_count; ++i) {
    int dx = rand() % width;
    int dy = rand() % height;
    if (controller.get_field().is_passable(dx, dy)) {
      int cost = 2 + rand() % 2;
      controller.get_field_mutable().set_passability_cost(dx, dy, cost);
    }
  }

  for (int i = 0; i < cfg.enemy_count; ++i) {
    bool placed = false;
    for (int attempt = 0; attempt < 50 && !placed; ++attempt) {
      int ex = rand() % width;
      int ey = rand() % height;
      if (controller.get_field().is_passable(ex, ey) &&
          controller.get_robot_at(ex, ey) == nullptr) {
        Robot* enemy =
            new Robot(cfg.enemy_hp, cfg.enemy_attack, cfg.enemy_energy,
                      cfg.enemy_xp, true, false, ex, ey, 1, 5);
        for (int r = 1; r < cfg.enemy_rank; ++r) {
          enemy->gain_xp(enemy->get_xp_to_next_rank());
        }
        enemy->consume_level_up();

        if (rand() % 100 < cfg.heal_chance_percent) {
          enemy->add_ability(new Heal());
        } else {
          enemy->add_ability(new Teleportation());
        }
        controller.add_robot(enemy);
        placed = true;
      }
    }
  }

  for (int i = 0; i < cfg.ally_count; ++i) {
    bool placed = false;
    for (int attempt = 0; attempt < 50 && !placed; ++attempt) {
      int ax = rand() % width;
      int ay = rand() % height;
      if (controller.get_field().is_passable(ax, ay) &&
          controller.get_robot_at(ax, ay) == nullptr) {
        Robot* ally = new Robot(cfg.ally_hp, cfg.ally_attack, 50, 100, false,
                                false, ax, ay, 2, 3);
        controller.add_robot(ally);
        placed = true;
      }
    }
  }

  for (int i = 0; i < cfg.factory_count; ++i) {
    bool placed = false;
    for (int attempt = 0; attempt < 50 && !placed; ++attempt) {
      int fx = rand() % (width - 2);
      int fy = rand() % (height - 2);
      Factory* factory =
          new Factory(fx, fy, cfg.factory_cooldown, cfg.enemy_hp,
                      cfg.enemy_attack, cfg.enemy_energy, cfg.enemy_xp);
      try {
        controller.add_factory(factory);
        placed = true;
      } catch (...) {
        delete factory;
      }
    }
  }

  controller.get_field_mutable().generate_cell_statuses(cfg.level_number);
}