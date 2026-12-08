#include "Overload.h"

#include "Robot.h"

Overload::Overload(int duration) : duration_(duration) {}

std::string Overload::get_name() const { return "Перегрузка"; }
int Overload::get_duration() const { return duration_; }
bool Overload::is_expired() const { return duration_ <= 0; }
void Overload::tick(Robot&) {}
void Overload::apply(Robot&) {}
int Overload::on_take_damage(Robot&, int incoming_damage) {
  return incoming_damage;
}
Status* Overload::clone() const { return new Overload(duration_); }

void Overload::use_item(Robot&) {}

bool Overload::is_item() const { return false; }