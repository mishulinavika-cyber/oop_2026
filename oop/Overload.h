#ifndef OVERLOAD_H
#define OVERLOAD_H

#include "Status.h"

class Overload : public Status {
 private:
  int duration_;

 public:
  explicit Overload(int duration = 1);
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