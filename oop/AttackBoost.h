#ifndef ATTACK_BOOST_H
#define ATTACK_BOOST_H
#include "Status.h"

class AttackBoost : public Status {
 private:
  int boost_amount_;
  int duration_;

 public:
  AttackBoost(int boost = 5, int dur = 3);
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