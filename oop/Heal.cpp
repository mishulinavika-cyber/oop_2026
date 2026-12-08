#include "Heal.h"

#include <string>

#include "Robot.h"
#include "Shield.h"

int Heal::get_energy_cost() const { return cost_; }
std::string Heal::get_name() const { return "Лечение"; }
std::string Heal::get_description() const {
  return "Восстанавливает " + std::to_string(heal_amount_) + " HP";
}
bool Heal::can_be_upgrade() const { return true; }
void Heal::upgrade() {
  heal_amount_ += 10;
  upgrade_level_++;
}
std::string Heal::get_upgrade_description() const {
  return "Увеличить лечение на 10";
}

AbilityResult Heal::use(Robot& user, GameController&, int, int) {
  AbilityResult result = AbilityResult::NOT_ENOUGH_ENERGY;
  if (user.get_energy() >= cost_) {
    user.deduct_energy(cost_);
    int new_health = user.get_health() + heal_amount_;
    int overheal = new_health - user.get_max_health();

    if (overheal > 0) {
      user.add_status(new Shield(overheal));
    }

    user.heal(heal_amount_);
    result = AbilityResult::SUCCESS;
  }
  return result;
}

bool Heal::requires_target() const { return false; }

int Heal::get_upgrade_level() const { return upgrade_level_; }
