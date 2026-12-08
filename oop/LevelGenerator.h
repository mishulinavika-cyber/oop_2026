#ifndef LEVEL_GENERATOR_H
#define LEVEL_GENERATOR_H

#include "GameController.h"
#include "ProceduralLevelConfig.h"

class LevelGenerator {
 protected:
  void place_or_reset_player(GameController& controller, int x, int y);
  void generate_procedural_level(GameController& controller,
                                 const ProceduralLevelConfig& cfg);

 public:
  virtual ~LevelGenerator() = default;
  virtual bool generate_level(GameController& controller, int level_number) = 0;
  virtual bool has_next_level(int current_level) const = 0;
  virtual int get_total_levels() const = 0;
};
#endif