#include "DifficultySettings.h"

#include <cstdlib>

DifficultySettings::DifficultySettings(GameDifficulty difficulty)
    : difficulty_(difficulty) {
  if (difficulty_ == GameDifficulty::NORMAL) {
    roll_random_modifiers(1);
  } else if (difficulty_ == GameDifficulty::HARD) {
    roll_random_modifiers(2);
  }
}

void DifficultySettings::roll_random_modifiers(int count) {
  active_modifiers_.clear();
  std::vector<GameModifier> pool = {GameModifier::ONE_ABILITY_PER_TURN,
                                    GameModifier::RANDOM_STATUS_EACH_TURN,
                                    GameModifier::KEEP_STATUSES_ON_LEVEL_UP,
                                    GameModifier::NO_ABILITY_UPGRADE};

  while (static_cast<int>(active_modifiers_.size()) < count &&
         active_modifiers_.size() < pool.size()) {
    int idx = std::rand() % static_cast<int>(pool.size());
    active_modifiers_.insert(pool[idx]);
  }
}

GameDifficulty DifficultySettings::get_difficulty() const {
  return difficulty_;
}

double DifficultySettings::get_enemy_stat_multiplier() const {
  double mult = 1.0;
  if (difficulty_ == GameDifficulty::EASY) mult = 0.8;
  if (difficulty_ == GameDifficulty::HARD) mult = 1.3;
  return mult;
}

bool DifficultySettings::has_modifier(GameModifier mod) const {
  return active_modifiers_.count(mod) > 0;
}

const std::set<GameModifier>& DifficultySettings::get_modifiers() const {
  return active_modifiers_;
}

std::string DifficultySettings::get_difficulty_name() const {
  if (difficulty_ == GameDifficulty::EASY) return "Лёгкая";
  if (difficulty_ == GameDifficulty::HARD) return "Сложная";
  return "Нормальная";
}

std::vector<std::string> DifficultySettings::get_modifier_descriptions() const {
  std::vector<std::string> result;
  for (GameModifier mod : active_modifiers_) {
    if (mod == GameModifier::ONE_ABILITY_PER_TURN) {
      result.push_back("Способность: только 1 раз за ход");
    } else if (mod == GameModifier::RANDOM_STATUS_EACH_TURN) {
      result.push_back("Каждый ход: случайный статус игроку");
    } else if (mod == GameModifier::KEEP_STATUSES_ON_LEVEL_UP) {
      result.push_back("Статусы сохраняются между уровнями");
    } else if (mod == GameModifier::NO_ABILITY_UPGRADE) {
      result.push_back("Улучшение способностей отключено");
    }
  }
  return result;
}

void DifficultySettings::set_state(GameDifficulty difficulty,
                                   const std::set<GameModifier>& modifiers) {
  difficulty_ = difficulty;
  active_modifiers_ = modifiers;
}
