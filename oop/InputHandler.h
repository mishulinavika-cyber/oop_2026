#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <string>

#include "Command.h"
#include "ControlLoadStatus.h"

class InputHandler {
 private:
  const int kMaxIgnoreChars = 10000;
  const size_t kRequiredCommandsCount = 10;

  char up_key_;
  char down_key_;
  char left_key_;
  char right_key_;
  char ability_key_;
  char inventory_key_;
  char display_key_;
  char quit_key_;
  char save_key_;
  char load_key_;

  ControlLoadStatus load_status_ = ControlLoadStatus::SUCCESS;

  char read_char() const;
  void set_default_controls();
  bool is_valid_key_char(char ch) const;
  char to_lower(char ch) const;
  bool is_upper_char(char ch) const;

 public:
  explicit InputHandler(const std::string& config_filename = "controls.txt");

  bool load_controls(const std::string& filename);
  ControlLoadStatus get_load_status() const;

  char get_up_key() const;
  char get_down_key() const;
  char get_left_key() const;
  char get_right_key() const;
  char get_ability_key() const;
  char get_inventory_key() const;
  char get_display_key() const;
  char get_quit_key() const;
  char get_save_key() const;
  char get_load_key() const;

  int get_int_input(int min, int max, const std::string& prompt = "") const;
  Command get_command() const;
};

#endif
