#include "EnergyPotion.h"

#include "Robot.h"

EnergyPotion::EnergyPotion(int amount) : energy_amount_(amount) {}
std::string EnergyPotion::get_name() const { return "Зелье энергии"; }
int EnergyPotion::get_duration() const { return 0; }
bool EnergyPotion::is_expired() const { return false; }
void EnergyPotion::tick(Robot&) {}
void EnergyPotion::apply(Robot&) {}
int EnergyPotion::on_take_damage(Robot&, int incoming_damage) {
  return incoming_damage;
}
Status* EnergyPotion::clone() const { return new EnergyPotion(energy_amount_); }
bool EnergyPotion::is_item() const { return true; }
void EnergyPotion::use_item(Robot& robot) {
  robot.restore_energy(energy_amount_);
}