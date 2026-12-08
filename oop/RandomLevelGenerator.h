#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H

#include <stdexcept>

#include "LevelGenerator.h"

template <int MaxLevels>
class RandomLevelGenerator : public LevelGenerator {
 private:
  const int kSizeGrowthInterval = 3;
  const int kSizeGrowthStep = 2;
  const int kWallDivisor = 10;
  const int kDifficultDivisor = 7;

  const int kBaseEnemyCount = 2;
  const int kEnemyRankGrowthInterval = 2;
  const int kEnemyHp = 50;
  const int kEnemyAttack = 5;
  const int kEnemyEnergy = 40;
  const int kEnemyXp = 80;
  const int kHealChancePercent = 50;

  const int kBaseAllyCount = 1;
  const int kAllyGrowthInterval = 2;
  const int kAllyHp = 70;
  const int kAllyAttack = 8;

  const int kBaseFactoryCount = 1;
  const int kFactoryGrowthInterval = 3;
  const int kFactoryCooldown = 10;

  int base_width_;
  int base_height_;

 public:
  RandomLevelGenerator(int width = 10, int height = 10);
  bool generate_level(GameController& controller, int level_number) override;
  bool has_next_level(int current_level) const override;
  int get_total_levels() const override;
};

template <int MaxLevels>
RandomLevelGenerator<MaxLevels>::RandomLevelGenerator(int width, int height)
    : base_width_(width), base_height_(height) {
  if (MaxLevels <= 0) {
    throw std::invalid_argument("MaxLevels must be greater than 0");
  }
}

template <int MaxLevels>
bool RandomLevelGenerator<MaxLevels>::generate_level(GameController& controller,
                                                     int level_number) {
  if (level_number < 1 || level_number > MaxLevels) {
    throw std::out_of_range("Level number is out of valid range");
  }

  int size_bonus = (level_number / kSizeGrowthInterval) * kSizeGrowthStep;

  ProceduralLevelConfig cfg{
      base_width_ + size_bonus,
      base_height_ + size_bonus,
      kWallDivisor,
      kDifficultDivisor,
      kBaseEnemyCount + level_number,
      1 + (level_number / kEnemyRankGrowthInterval),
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

template <int MaxLevels>
bool RandomLevelGenerator<MaxLevels>::has_next_level(int current_level) const {
  return current_level < MaxLevels;
}

template <int MaxLevels>
int RandomLevelGenerator<MaxLevels>::get_total_levels() const {
  return MaxLevels;
}

#endif