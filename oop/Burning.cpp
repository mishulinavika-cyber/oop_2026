#include "Burning.h"

#include "Robot.h"

Burning::Burning(int duration, int damage_per_turn)
    : duration_(duration), damage_per_turn_(damage_per_turn) {}

std::string Burning::get_name() const { return "Горение"; }
int Burning::get_duration() const { return duration_; }
bool Burning::is_expired() const { return duration_ <= 0; }
void Burning::tick(Robot& robot) {
  robot.take_damage(damage_per_turn_);
  duration_--;
}
void Burning::apply(Robot&) { duration_++; }
int Burning::on_take_damage(Robot&, int incoming_damage) {
  return incoming_damage;
}
Status* Burning::clone() const {
  return new Burning(duration_, damage_per_turn_);
}

void Burning::use_item(Robot&) {}

bool Burning::is_item() const { return false; }