#ifndef GAME_FIELD_H
#define GAME_FIELD_H

#include <vector>

#include "Cell.h"

class GameField {
 private:
  const int kMinWidth = 5;
  const int kMaxWidth = 25;
  const int kMinHeight = 5;
  const int kMaxHeight = 40;

  int width_;
  int height_;
  std::vector<std::vector<Cell>> grid_;
  std::vector<std::vector<bool>> known_;

  void validate_size(int width, int height);

 public:
  GameField(int width, int height);
  GameField(GameField&& other) noexcept;
  GameField& operator=(GameField&& other) noexcept;

  int get_width() const;
  int get_height() const;
  int get_cell_passability_cost(int x, int y) const;
  const Cell& get_cell(int x, int y) const;
  Cell& get_cell_mutable(int x, int y);

  void set_passability_cost(int x, int y, int cost);
  void reveal_area(int cx, int cy, int radius);
  void set_cell_passable(int x, int y, bool is_passable);

  bool is_known(int x, int y) const;
  bool is_visible_from(int x, int y, int cx, int cy, int radius) const;
  bool is_valid_coordinate(int x, int y) const;
  bool is_passable(int x, int y) const;

  void generate_cell_statuses(int level_number = 1);

  void set_cell_known(int x, int y, bool known);
  void add_status_to_cell(int x, int y, Status* status);
};

#endif