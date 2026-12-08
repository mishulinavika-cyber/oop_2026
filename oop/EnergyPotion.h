#ifndef ENERGY_POTION_H
#define ENERGY_POTION_H
#include "Status.h"

class EnergyPotion : public Status {
 private:
  int energy_amount_;

 public:
  explicit EnergyPotion(int amount = 15);
  std::string get_name() const override;
  int get_duration() const override;
  bool is_expired() const override;
  void tick(Robot& robot) override;
  void apply(Robot& robot) override;
  int on_take_damage(Robot& robot, int incoming_damage) override;
  Status* clone() const override;
  bool is_item() const override;
  void use_item(Robot& robot) override;
};
#endif