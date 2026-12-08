#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include <vector>

#include "Factory.h"
#include "GameField.h"
#include "Robot.h"

class GameController {
 private:
  const int kXpPerEnemyKill = 30;

  GameField field_;
  std::vector<Robot*> robots_;
  std::vector<Factory*> factories_;
  int initial_enemy_count_ = 0;
  double enemy_multiplier_ = 1.0;

  bool is_cell_passable(int x, int y) const;
  void spawn_enemy_from_factory(const Factory& factory);
  void get_random_direction(int& dx, int& dy) const;

  void apply_cell_statuses_to_robot(Robot& robot, int x, int y);

 public:
  GameController(int width, int height);
  ~GameController();

  GameController(const GameController&) = delete;
  GameController& operator=(const GameController&) = delete;

  GameField& get_field_mutable();
  int get_initial_enemy_count() const;
  int get_alive_enemy_count() const;
  const GameField& get_field() const;
  const std::vector<Robot*>& get_robots() const;
  const std::vector<Factory*>& get_factories() const;
  Robot* get_robot_at(int x, int y) const;
  double get_enemy_multiplier() const;

  void add_robot(Robot* robot);
  void add_factory(Factory* factory);
  int move_robot(Robot& robot, int dx, int dy, int max_distance = -1);
  void remove_dead_robots();
  void process_robots_turns();
  void restore_energy_all(int amount);
  void process_factories();
  void use_robot_ability(Robot& robot);
  void clear_level();
  void set_initial_enemy_count(int count);
  void swap_state(GameController& other);
  void set_enemy_multiplier(double mult);
};

#endif
