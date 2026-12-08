#ifndef SHIELD_H
#define SHIELD_H

#include "Status.h"

class Shield : public Status {
 private:
  int block_amount_;

 public:
  explicit Shield(int block_amount = 10);
  std::string get_name() const override;
  int get_duration() const override;
  bool is_expired() const override;
  void tick(Robot& robot) override;
  void apply(Robot& robot) override;
  int get_block_amount() const;
  void reduce_block(int amount);
  int on_take_damage(Robot& robot, int incoming_damage) override;
  Status* clone() const override;
  void use_item(Robot& robot) override;
  bool is_item() const override;
};

#endif