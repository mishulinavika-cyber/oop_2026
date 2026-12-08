#include "Shield.h"

#include "Robot.h"

Shield::Shield(int block_amount) : block_amount_(block_amount) {}

std::string Shield::get_name() const { return "Щит"; }
int Shield::get_duration() const { return block_amount_ > 0 ? 1 : 0; }
bool Shield::is_expired() const { return block_amount_ <= 0; }
void Shield::tick(Robot&) {}
void Shield::apply(Robot&) { block_amount_ += 10; }
int Shield::get_block_amount() const { return block_amount_; }

void Shield::reduce_block(int amount) {
  block_amount_ -= amount;
  if (block_amount_ < 0) block_amount_ = 0;
}

int Shield::on_take_damage(Robot&, int incoming_damage) {
  int remaining = incoming_damage;
  if (block_amount_ > 0) {
    if (block_amount_ >= incoming_damage) {
      block_amount_ -= incoming_damage;
      remaining = 0;
    } else {
      remaining = incoming_damage - block_amount_;
      block_amount_ = 0;
    }
  }
  return remaining;
}

Status* Shield::clone() const { return new Shield(block_amount_); }

void Shield::use_item(Robot&) {}

bool Shield::is_item() const { return false; }