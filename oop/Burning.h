#ifndef BURNING_H
#define BURNING_H

#include "Status.h"

class Burning : public Status {
 private:
  int duration_;
  int damage_per_turn_;

 public:
  Burning(int duration, int damage_per_turn = 5);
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