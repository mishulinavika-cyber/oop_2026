#ifndef CELL_H
#define CELL_H

#include <vector>

#include "Status.h"

class Cell {
 private:
  bool is_passable_;
  int passability_cost_;
  std::vector<Status*> statuses_;

 public:
  Cell(bool is_passable = true, int passability_cost = 1);
  ~Cell();

  Cell(Cell&& other) noexcept;
  Cell& operator=(Cell&& other) noexcept;

  Cell(const Cell&) = delete;
  Cell& operator=(const Cell&) = delete;

  bool is_passable() const;
  int get_passability_cost() const;

  void set_passability_cost(int cost);
  void set_passable(bool is_passable);

  void add_status(Status* status);
  const std::vector<Status*>& get_statuses() const;
  int get_status_count() const;
  Status* remove_status(size_t index);
};

#endif