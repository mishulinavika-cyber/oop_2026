#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <fstream>
#include <string>

#include "DifficultySettings.h"
#include "GameController.h"
#include "GameModeType.h"

class SaveManager {
 private:
  const std::string kSaveHeader = "ROBO_ARENA_SAVE_V1";

  std::string mode_to_string(GameModeType mode) const;
  GameModeType string_to_mode(const std::string& str) const;
  Ability* create_ability(const std::string& name, int upgrade_level) const;
  Status* create_status(const std::string& name, int duration) const;

  void save_field(std::ofstream& file, const GameField& field) const;
  void save_factories(std::ofstream& file,
                      const std::vector<Factory*>& factories) const;
  void save_robots(std::ofstream& file,
                   const std::vector<Robot*>& robots) const;

  void load_field(std::ifstream& file, GameField& field) const;
  void load_factories(std::ifstream& file, GameController& controller) const;
  void load_robots(std::ifstream& file, GameController& controller) const;

  void parse_named_int(std::ifstream& file, std::string& out_name,
                       int& out_val) const;

 public:
  SaveManager() = default;

  void save_game(const std::string& filename, GameModeType mode,
                 int current_level, const DifficultySettings& difficulty,
                 const GameController& controller) const;

  GameModeType peek_save_mode(const std::string& filename) const;

  void load_game(const std::string& filename, GameModeType expected_mode,
                 int& out_level, DifficultySettings& out_difficulty,
                 GameController& target_controller) const;
};

#endif
