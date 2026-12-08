#include "Factory.h"

#include <stdexcept>

Factory::Factory(int x, int y, int cooldown, int enemy_health, int enemy_attack,
                 int enemy_max_energy, int enemy_xp) {
  x_ = x;
  y_ = y;
  cooldown_ = cooldown;
  turn_counter_ = 0;
  enemy_health_ = enemy_health;
  enemy_attack_ = enemy_attack;
  enemy_max_energy_ = enemy_max_energy;
  enemy_xp_ = enemy_xp;
}

int Factory::get_x() const { return x_; }
int Factory::get_y() const { return y_; }
int Factory::get_enemy_health() const { return enemy_health_; }
int Factory::get_enemy_attack() const { return enemy_attack_; }
int Factory::get_enemy_max_energy() const { return enemy_max_energy_; }
int Factory::get_enemy_xp() const { return enemy_xp_; }
int Factory::get_cooldown() const { return cooldown_; }
int Factory::get_turn_counter() const { return turn_counter_; }

bool Factory::is_factory_cell(int x, int y) const {
  return (x >= x_ && x < x_ + 2 && y >= y_ && y < y_ + 2);
}
bool Factory::should_spawn() const { return (turn_counter_ >= cooldown_); }
void Factory::on_turn() { turn_counter_++; }
void Factory::reset_spawn_counter() { turn_counter_ = 0; }
Robot* Factory::spawn_enemy(int x, int y) const {
  return new Robot(enemy_health_, enemy_attack_, enemy_max_energy_, enemy_xp_,
                   true, false, x, y, 1, 5);
}

void Factory::set_turn_counter(int counter) {
  if (counter < 0 || counter > cooldown_) {
    throw std::invalid_argument("Invalid factory turn counter");
  }
  turn_counter_ = counter;
}