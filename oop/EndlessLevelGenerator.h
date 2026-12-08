#ifndef ENDLESS_LEVEL_GENERATOR_H
#define ENDLESS_LEVEL_GENERATOR_H

#include "LevelGenerator.h"

class EndlessLevelGenerator : public LevelGenerator {
 private:
  const int kSizeGrowthInterval = 2;
  const int kSizeGrowthStep = 2;
  const int kWallDivisor = 8;
  const int kDifficultDivisor = 7;
  const int kBaseEnemyCount = 3;
  const int kEnemiesPerLevel = 2;
  const int kEnemyHp = 60;
  const int kEnemyAttack = 8;
  const int kEnemyEnergy = 40;
  const int kEnemyXp = 100;
  const int kHealChancePercent = 33;
  const int kBaseAllyCount = 1;
  const int kAllyGrowthInterval = 3;
  const int kAllyHp = 80;
  const int kAllyAttack = 10;
  const int kBaseFactoryCount = 2;
  const int kFactoryGrowthInterval = 2;
  const int kFactoryCooldown = 10;

  int base_width_;
  int base_height_;

 public:
  EndlessLevelGenerator(int width = 10, int height = 10);
  bool generate_level(GameController& controller, int level_number) override;
  bool has_next_level(int current_level) const override;
  int get_total_levels() const override;
};

#endif