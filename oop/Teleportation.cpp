#include "Teleportation.h"

#include <cmath>
#include <string>

#include "GameController.h"
#include "Robot.h"

int Teleportation::get_energy_cost() const { return cost_; }
std::string Teleportation::get_name() const { return "Телепортация"; }
std::string Teleportation::get_description() const {
  return "Перемещение на клетку в радиусе " + std::to_string(radius_);
}
bool Teleportation::can_be_upgrade() const { return true; }
void Teleportation::upgrade() {
  cost_ = std::max(5, cost_ - 5);
  upgrade_level_++;
}
std::string Teleportation::get_upgrade_description() const {
  return "Снизить стоимость энергии на 5";
}

AbilityResult Teleportation::use(Robot& user, GameController& controller,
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

  if (!controller.get_field().is_passable(target_x, target_y)) {
    return AbilityResult::IMPASSABLE_CELL;
  }

  if (controller.get_robot_at(target_x, target_y) != nullptr) {
    return AbilityResult::CELL_OCCUPIED;
  }

  user.deduct_energy(cost_);
  user.set_position(target_x, target_y);
  return AbilityResult::SUCCESS;
}

bool Teleportation::requires_target() const { return true; }

int Teleportation::get_upgrade_level() const { return upgrade_level_; }