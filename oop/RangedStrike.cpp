#include "RangedStrike.h"

#include <cmath>
#include <string>

#include "Burning.h"
#include "GameController.h"
#include "Robot.h"

int RangedStrike::get_energy_cost() const { return cost_; }
std::string RangedStrike::get_name() const { return "Дальний удар"; }
std::string RangedStrike::get_description() const {
  return "Наносит " + std::to_string(damage_) +
         " урона одному врагу в радиусе " + std::to_string(radius_);
}
bool RangedStrike::can_be_upgrade() const { return true; }
void RangedStrike::upgrade() {
  damage_ += 5;
  upgrade_level_++;
}
std::string RangedStrike::get_upgrade_description() const {
  return "Увеличить урон на 5";
}

AbilityResult RangedStrike::use(Robot& user, GameController& controller,
                                int target_x, int target_y) {
  if (user.get_energy() < cost_) {
    return AbilityResult::NOT_ENOUGH_ENERGY;
  }

  if (!controller.get_field().is_valid_coordinate(target_x, target_y)) {
    return AbilityResult::INVALID_TARGET;
  }

  int dist =
      std::abs(user.get_x() - target_x) + std::abs(user.get_y() - target_y);

  if (dist > radius_) {
    return AbilityResult::OUT_OF_RANGE;
  }

  Robot* target = controller.get_robot_at(target_x, target_y);

  if (target == nullptr || target->get_health() <= 0 ||
      target->is_enemy() == user.is_enemy()) {
    return AbilityResult::INVALID_TARGET;
  }

  user.deduct_energy(cost_);
  target->take_damage(damage_);
  target->add_status(new Burning(3, 5));
  return AbilityResult::SUCCESS;
}

bool RangedStrike::requires_target() const { return true; }

int RangedStrike::get_upgrade_level() const { return upgrade_level_; }