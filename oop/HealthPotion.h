#ifndef HEALTH_POTION_H
#define HEALTH_POTION_H

#include "Status.h"

class HealthPotion : public Status {
 private:
  int heal_amount_;

 public:
  explicit HealthPotion(int heal_amount = 20);

  std::string get_name() const override;
  int get_duration() const override;
  bool is_expired() const override;
  void tick(Robot& robot) override;
  void apply(Robot& robot) override;
  int on_take_damage(Robot& robot, int incoming_damage) override;
  Status* clone() const override;
  void use_item(Robot& robot) override;
  bool is_item() const override;
};

#endif