#ifndef DIFFICULTY_SETTINGS_H
#define DIFFICULTY_SETTINGS_H

#include <set>
#include <string>
#include <vector>

#include "GameDifficulty.h"
#include "GameModifier.h"

class DifficultySettings {
 private:
  GameDifficulty difficulty_ = GameDifficulty::EASY;
  std::set<GameModifier> active_modifiers_;

  void roll_random_modifiers(int count);

 public:
  DifficultySettings() = default;
  explicit DifficultySettings(GameDifficulty difficulty);

  GameDifficulty get_difficulty() const;
  double get_enemy_stat_multiplier() const;
  bool has_modifier(GameModifier mod) const;
  const std::set<GameModifier>& get_modifiers() const;

  std::string get_difficulty_name() const;
  std::vector<std::string> get_modifier_descriptions() const;

  void set_state(GameDifficulty difficulty,
                 const std::set<GameModifier>& modifiers);
};

#endif
