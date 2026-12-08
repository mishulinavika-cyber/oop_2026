#include "Cell.h"

#include <stdexcept>

Cell::Cell(bool is_passable, int passability_cost) {
  if (passability_cost < 1) {
    throw std::invalid_argument("Passability cost must be >= 1");
  }
  is_passable_ = is_passable;
  passability_cost_ = passability_cost;
}

Cell::~Cell() {
  for (Status* status : statuses_) {
    delete status;
  }
  statuses_.clear();
}

Cell::Cell(Cell&& other) noexcept
    : is_passable_(other.is_passable_),
      passability_cost_(other.passability_cost_),
      statuses_(std::move(other.statuses_)) {}

Cell& Cell::operator=(Cell&& other) noexcept {
  if (this != &other) {
    for (Status* status : statuses_) {
      delete status;
    }
    statuses_.clear();

    is_passable_ = other.is_passable_;
    passability_cost_ = other.passability_cost_;
    statuses_ = std::move(other.statuses_);
  }
  return *this;
}

bool Cell::is_passable() const { return is_passable_; }

int Cell::get_passability_cost() const { return passability_cost_; }

void Cell::set_passability_cost(int cost) {
  if (cost < 1) {
    throw std::invalid_argument("Passability cost must be >= 1");
  }
  passability_cost_ = cost;
}

void Cell::set_passable(bool is_passable) { is_passable_ = is_passable; }

void Cell::add_status(Status* status) {
  if (status != nullptr) {
    statuses_.push_back(status);
  }
}

const std::vector<Status*>& Cell::get_statuses() const { return statuses_; }
int Cell::get_status_count() const { return statuses_.size(); }

Status* Cell::remove_status(size_t index) {
  Status* removed = nullptr;
  if (index < statuses_.size()) {
    removed = statuses_[index];
    statuses_.erase(statuses_.begin() + index);
  }
  return removed;
}