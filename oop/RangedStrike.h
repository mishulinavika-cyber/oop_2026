#ifndef RANGED_STRIKE_H
#define RANGED_STRIKE_H

#include "Ability.h"

class RangedStrike : public Ability {
 private:
  int radius_ = 3;
  int damage_ = 20;
  int cost_ = 10;
  int upgrade_level_ = 0;

 public:
  AbilityResult use(Robot& user, GameController& controller, int target_x,
                    int target_y) override;

  int get_energy_cost() const override;
  std::string get_name() const override;
  std::string get_description() const override;
  std::string get_upgrade_description() const override;

  bool can_be_upgrade() const override;
  bool requires_target() const override;
  void upgrade() override;
  int get_upgrade_level() const override;
};

#endif