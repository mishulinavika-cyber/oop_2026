#include "EndlessLevelGenerator.h"

#include <stdexcept>

EndlessLevelGenerator::EndlessLevelGenerator(int width, int height)
    : base_width_(width), base_height_(height) {}

bool EndlessLevelGenerator::generate_level(GameController& controller,
                                           int level_number) {
  if (level_number < 1) {
    throw std::out_of_range("Номер уровня должен быть положительным");
  }

  int size_bonus = (level_number / kSizeGrowthInterval) * kSizeGrowthStep;

  ProceduralLevelConfig cfg{
      base_width_ + size_bonus,
      base_height_ + size_bonus,
      kWallDivisor,
      kDifficultDivisor,
      kBaseEnemyCount + level_number * kEnemiesPerLevel,
      1 + level_number,
      kEnemyHp,
      kEnemyAttack,
      kEnemyEnergy,
      kEnemyXp,
      kHealChancePercent,
      kBaseAllyCount + (level_number / kAllyGrowthInterval),
      kAllyHp,
      kAllyAttack,
      kBaseFactoryCount + (level_number / kFactoryGrowthInterval),
      kFactoryCooldown,
      level_number};
  generate_procedural_level(controller, cfg);
  return true;
}

bool EndlessLevelGenerator::has_next_level(int) const { return true; }

int EndlessLevelGenerator::get_total_levels() const { return 0; }