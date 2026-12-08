#ifndef STATUS_H
#define STATUS_H

#include <string>

class Robot;

class Status {
 public:
  virtual ~Status() = default;
  virtual std::string get_name() const = 0;
  virtual int get_duration() const = 0;
  virtual bool is_expired() const = 0;
  virtual void tick(Robot& robot) = 0;
  virtual void apply(Robot& robot) = 0;
  virtual int on_take_damage(Robot& robot, int incoming_damage) = 0;
  virtual Status* clone() const = 0;
  virtual void use_item(Robot& robot) = 0;
  virtual bool is_item() const = 0;
};

#endif