#ifndef FACTORY_H
#define FACTORY_H

#include "Robot.h"

class Factory {
 private:
  int x_;
  int y_;
  int cooldown_;
  int turn_counter_;
  int enemy_health_;
  int enemy_attack_;
  int enemy_max_energy_;
  int enemy_xp_;

 public:
  Factory(int x, int y, int cooldown, int enemy_health, int enemy_attack,
          int enemy_max_energy, int enemy_xp);
  ~Factory() = default;

  int get_x() const;
  int get_y() const;
  int get_enemy_health() const;
  int get_enemy_attack() const;
  int get_enemy_max_energy() const;
  int get_enemy_xp() const;
  int get_cooldown() const;
  int get_turn_counter() const;

  void set_turn_counter(int counter);
  bool is_factory_cell(int x, int y) const;
  bool should_spawn() const;
  void on_turn();
  void reset_spawn_counter();
  Robot* spawn_enemy(int x, int y) const;
};

#endif