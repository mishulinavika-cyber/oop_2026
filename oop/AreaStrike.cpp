#include "AreaStrike.h"

#include <cmath>
#include <string>

#include "GameController.h"
#include "Overload.h"
#include "Robot.h"

int AreaStrike::get_energy_cost() const { return cost_; }
std::string AreaStrike::get_name() const { return "Удар вокруг"; }
std::string AreaStrike::get_description() const {
  return "Наносит " + std::to_string(damage_) +
         " урона всем врагам в радиусе " + std::to_string(radius_);
}
bool AreaStrike::can_be_upgrade() const { return true; }
void AreaStrike::upgrade() {
  radius_++;
  damage_ += 3;
  upgrade_level_++;
}
std::string AreaStrike::get_upgrade_description() const {
  return "Увеличить радиус на 1 и урон на 3";
}

AbilityResult AreaStrike::use(Robot& user, GameController& controller, int,
                              int) {
  AbilityResult result = AbilityResult::NOT_ENOUGH_ENERGY;
  if (user.get_energy() >= cost_) {
    user.deduct_energy(cost_);
    int user_x = user.get_x();
    int user_y = user.get_y();

    for (Robot* robot : controller.get_robots()) {
      if (robot->get_health() > 0 && robot != &user) {
        int dist = std::abs(robot->get_x() - user_x) +
                   std::abs(robot->get_y() - user_y);
        if (dist <= radius_ && robot->is_enemy() != user.is_enemy()) {
          robot->take_damage(damage_);
          robot->add_status(new Overload(1));
        }
      }
    }
    result = AbilityResult::SUCCESS;
  }
  return result;
}

bool AreaStrike::requires_target() const { return false; }

int AreaStrike::get_upgrade_level() const { return upgrade_level_; }
