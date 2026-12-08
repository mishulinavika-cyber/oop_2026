#ifndef FIXED_LEVEL_GENERATOR_H
#define FIXED_LEVEL_GENERATOR_H

#include <fstream>
#include <sstream>
#include <string>

#include "LevelGenerator.h"

class FixedLevelGenerator : public LevelGenerator {
 private:
  std::string filename_;
  int total_levels_ = 0;
  int current_level_ = 0;

  std::istringstream get_next_data_line(std::ifstream& file) const;
  bool load_level_from_file(GameController& controller, int level_number);
  void load_robots(std::ifstream& file, GameController& controller, int count,
                   bool is_enemy);

 public:
  explicit FixedLevelGenerator(const std::string& filename);
  bool generate_level(GameController& controller, int level_number) override;
  bool has_next_level(int current_level) const override;
  int get_total_levels() const override;
};

#endif