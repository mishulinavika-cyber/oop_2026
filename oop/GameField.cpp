#include "GameField.h"

#include <cmath>
#include <cstdlib>
#include <stdexcept>

#include "AttackBoost.h"
#include "Burning.h"
#include "EnergyPotion.h"
#include "HealthPotion.h"
#include "Overload.h"
#include "Shield.h"
#include "Slowdown.h"

GameField::GameField(int width, int height) {
  validate_size(width, height);
  width_ = width;
  height_ = height;

  grid_.resize(height);
  known_.resize(height);

  for (int y = 0; y < height; ++y) {
    grid_[y].resize(width);
    known_[y].resize(width, false);
    for (int x = 0; x < width; ++x) {
      grid_[y][x] = Cell(true);
    }
  }
}

GameField::GameField(GameField&& other) noexcept
    : width_(other.width_),
      height_(other.height_),
      grid_(std::move(other.grid_)),
      known_(std::move(other.known_)) {
  other.width_ = 0;
  other.height_ = 0;
}

GameField& GameField::operator=(GameField&& other) noexcept {
  if (this != &other) {
    width_ = other.width_;
    height_ = other.height_;
    grid_ = std::move(other.grid_);
    known_ = std::move(other.known_);
    other.width_ = 0;
    other.height_ = 0;
  }
  return *this;
}

void GameField::validate_size(int width, int height) {
  if (width < kMinWidth || width > kMaxWidth || height < kMinHeight ||
      height > kMaxHeight) {
    throw std::invalid_argument("Invalid field size");
  }
}

bool GameField::is_valid_coordinate(int x, int y) const {
  return x >= 0 && x < width_ && y >= 0 && y < height_;
}

int GameField::get_width() const { return width_; }
int GameField::get_height() const { return height_; }
int GameField::get_cell_passability_cost(int x, int y) const {
  int cost = 1;

  if (!is_valid_coordinate(x, y)) {
    throw std::out_of_range("Coordinates are out of field bounds");
  } else {
    cost = grid_[y][x].get_passability_cost();
  }

  return cost;
}

void GameField::set_passability_cost(int x, int y, int cost) {
  if (is_valid_coordinate(x, y)) {
    grid_[y][x].set_passability_cost(cost);
  }
}

void GameField::set_cell_passable(int x, int y, bool is_passable) {
  if (is_valid_coordinate(x, y)) {
    grid_[y][x].set_passable(is_passable);
  }
}

bool GameField::is_passable(int x, int y) const {
  bool res = false;
  if (is_valid_coordinate(x, y)) {
    res = grid_[y][x].is_passable();
  }
  return res;
}

bool GameField::is_known(int x, int y) const {
  bool res = false;
  if (is_valid_coordinate(x, y)) {
    res = known_[y][x];
  }
  return res;
}

bool GameField::is_visible_from(int x, int y, int cx, int cy,
                                int radius) const {
  bool res = false;
  if (is_valid_coordinate(x, y)) {
    int dist = std::abs(x - cx) + std::abs(y - cy);
    res = (dist <= radius);
  }
  return res;
}

void GameField::reveal_area(int cx, int cy, int radius) {
  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      if (is_visible_from(x, y, cx, cy, radius)) {
        known_[y][x] = true;
      }
    }
  }
}

void GameField::generate_cell_statuses(int level_number) {
  int empty_chance = std::max(30, 75 - level_number * 5);
  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      if (grid_[y][x].is_passable()) {
        int roll = rand() % 100;
        int status_count = 0;

        if (roll >= empty_chance) {
          status_count = (roll < 92) ? 1 : 2;
        }

        for (int i = 0; i < status_count; ++i) {
          int type = rand() % 7;
          Status* status = nullptr;
          switch (type) {
            case 0:
              status = new Slowdown(1);
              break;
            case 1:
              status = new Overload(1);
              break;
            case 2:
              status = new Burning(2, 5);
              break;
            case 3:
              status = new Shield(10);
              break;
            case 4:
              status = new HealthPotion(20);
              break;
            case 5:
              status = new EnergyPotion(15);
              break;
            case 6:
              status = new AttackBoost(5, 3);
              break;
          }
          if (status != nullptr) {
            grid_[y][x].add_status(status);
          }
        }
      }
    }
  }
}
const Cell& GameField::get_cell(int x, int y) const {
  if (!is_valid_coordinate(x, y)) {
    throw std::out_of_range("Coordinates are out of field bounds");
  }
  return grid_[y][x];
}

Cell& GameField::get_cell_mutable(int x, int y) {
  if (!is_valid_coordinate(x, y)) {
    throw std::out_of_range("Coordinates are out of field bounds");
  }
  return grid_[y][x];
}

void GameField::set_cell_known(int x, int y, bool known) {
  if (!is_valid_coordinate(x, y)) {
    throw std::out_of_range("Invalid cell coordinates");
  }
  known_[y][x] = known;
}

void GameField::add_status_to_cell(int x, int y, Status* status) {
  if (!is_valid_coordinate(x, y)) {
    delete status;
    throw std::out_of_range("Invalid cell coordinates");
  }
  grid_[y][x].add_status(status);
}
