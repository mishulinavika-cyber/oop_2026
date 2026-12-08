#include "HealthPotion.h"

#include "Robot.h"

HealthPotion::HealthPotion(int heal_amount) : heal_amount_(heal_amount) {}

std::string HealthPotion::get_name() const { return "Зелье лечения"; }
int HealthPotion::get_duration() const { return 0; }
bool HealthPotion::is_expired() const { return false; }
void HealthPotion::tick(Robot&) {}
void HealthPotion::apply(Robot&) {}
int HealthPotion::on_take_damage(Robot&, int incoming_damage) {
  return incoming_damage;
}
Status* HealthPotion::clone() const { return new HealthPotion(heal_amount_); }
void HealthPotion::use_item(Robot& robot) { robot.heal(heal_amount_); }
bool HealthPotion::is_item() const { return true; }