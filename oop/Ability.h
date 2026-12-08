#ifndef ABILITY_H
#define ABILITY_H

#include <string>

#include "AbilityResult.h"

class Robot;
class GameController;

class Ability {
 public:
  virtual ~Ability() = default;

  virtual AbilityResult use(Robot& user, GameController& controller,
                            int target_x = -1, int target_y = -1) = 0;

  virtual int get_energy_cost() const = 0;

  virtual std::string get_name() const = 0;

  virtual std::string get_description() const = 0;

  virtual bool can_be_upgrade() const = 0;

  virtual void upgrade() = 0;

  virtual bool requires_target() const = 0;

  virtual std::string get_upgrade_description() const = 0;

  virtual int get_upgrade_level() const = 0;
};

#endif