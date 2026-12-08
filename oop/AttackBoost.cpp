#include "AttackBoost.h"

#include "Robot.h"

AttackBoost::AttackBoost(int boost, int dur)
    : boost_amount_(boost), duration_(dur) {}
std::string AttackBoost::get_name() const { return "Буст атаки"; }
int AttackBoost::get_duration() const { return duration_; }
bool AttackBoost::is_expired() const { return duration_ <= 0; }
void AttackBoost::tick(Robot& robot) {
  duration_--;
  if (duration_ <= 0) robot.remove_attack_boost();
}
void AttackBoost::apply(Robot& robot) {
  robot.apply_attack_boost(boost_amount_);
}
int AttackBoost::on_take_damage(Robot&, int incoming_damage) {
  return incoming_damage;
}
Status* AttackBoost::clone() const {
  return new AttackBoost(boost_amount_, duration_);
}
bool AttackBoost::is_item() const { return true; }
void AttackBoost::use_item(Robot& robot) { robot.remove_status(get_name()); }