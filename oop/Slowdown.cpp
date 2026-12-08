#include "Slowdown.h"

#include "Robot.h"

Slowdown::Slowdown(int duration) : duration_(duration) {}

std::string Slowdown::get_name() const { return "Замедление"; }
int Slowdown::get_duration() const { return duration_; }
bool Slowdown::is_expired() const { return duration_ <= 0; }

void Slowdown::tick(Robot&) { duration_--; }

void Slowdown::apply(Robot&) { duration_++; }

int Slowdown::on_take_damage(Robot&, int incoming_damage) {
  return incoming_damage;
}

Status* Slowdown::clone() const { return new Slowdown(duration_); }

void Slowdown::use_item(Robot& robot) { (void)robot; }

bool Slowdown::is_item() const { return false; }