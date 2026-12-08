#include "InputHandler.h"

#include <termios.h>
#include <unistd.h>

#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>

InputHandler::InputHandler(const std::string& config_filename) {
  set_default_controls();
  if (!config_filename.empty()) {
    load_controls(config_filename);
  }
}

void InputHandler::set_default_controls() {
  up_key_ = 'w';
  down_key_ = 's';
  left_key_ = 'a';
  right_key_ = 'd';
  ability_key_ = 'e';
  inventory_key_ = 'r';
  display_key_ = 'v';
  quit_key_ = 'q';
  save_key_ = 'f';
  load_key_ = 't';
}

bool InputHandler::is_valid_key_char(char ch) const {
  return std::isalpha(static_cast<unsigned char>(ch)) != 0;
}

char InputHandler::to_lower(char ch) const {
  return static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
}

bool InputHandler::is_upper_char(char ch) const {
  return std::isupper(static_cast<unsigned char>(ch)) != 0;
}

bool InputHandler::load_controls(const std::string& filename) {
  ControlLoadStatus status = ControlLoadStatus::SUCCESS;
  std::ifstream file(filename);

  if (!file.is_open()) {
    status = ControlLoadStatus::FILE_NOT_FOUND;
  }

  std::set<std::string> seen_commands;
  std::set<char> used_keys;

  char temp_up = 0, temp_down = 0, temp_left = 0, temp_right = 0;
  char temp_ability = 0, temp_inventory = 0, temp_display = 0, temp_quit = 0,
       temp_save = 0, temp_load = 0;

  std::string line;
  while (status == ControlLoadStatus::SUCCESS && std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }

    if (!line.empty() && line[0] != '#') {
      std::istringstream iss(line);
      std::string command_name;
      std::string key_str;
      std::string extra;

      if (!(iss >> command_name >> key_str) || (iss >> extra) ||
          key_str.length() != 1) {
        status = ControlLoadStatus::INVALID_FORMAT;
      } else {
        char raw_key = key_str[0];
        char normalized_key = to_lower(raw_key);

        if (!is_valid_key_char(raw_key)) {
          status = ControlLoadStatus::INVALID_CHAR;
        } else if (seen_commands.count(command_name) > 0 ||
                   used_keys.count(normalized_key) > 0) {
          status = ControlLoadStatus::DUPLICATE_OR_CONFLICT;
        } else if (command_name == "UP") {
          temp_up = normalized_key;
        } else if (command_name == "DOWN") {
          temp_down = normalized_key;
        } else if (command_name == "LEFT") {
          temp_left = normalized_key;
        } else if (command_name == "RIGHT") {
          temp_right = normalized_key;
        } else if (command_name == "ABILITY") {
          temp_ability = normalized_key;
        } else if (command_name == "INVENTORY") {
          temp_inventory = normalized_key;
        } else if (command_name == "DISPLAY") {
          temp_display = normalized_key;
        } else if (command_name == "QUIT") {
          temp_quit = normalized_key;
        } else if (command_name == "SAVE") {
          temp_save = normalized_key;
        } else if (command_name == "LOAD") {
          temp_load = normalized_key;
        } else {
          status = ControlLoadStatus::UNKNOWN_COMMAND;
        }

        if (status == ControlLoadStatus::SUCCESS) {
          seen_commands.insert(command_name);
          used_keys.insert(normalized_key);
        }
      }
    }
  }

  if (status == ControlLoadStatus::SUCCESS &&
      seen_commands.size() != kRequiredCommandsCount) {
    status = ControlLoadStatus::INCOMPLETE_CONFIG;
  }

  load_status_ = status;
  if (load_status_ == ControlLoadStatus::SUCCESS) {
    up_key_ = temp_up;
    down_key_ = temp_down;
    left_key_ = temp_left;
    right_key_ = temp_right;
    ability_key_ = temp_ability;
    inventory_key_ = temp_inventory;
    display_key_ = temp_display;
    quit_key_ = temp_quit;
    save_key_ = temp_save;
    load_key_ = temp_load;
  } else {
    set_default_controls();
  }

  return load_status_ == ControlLoadStatus::SUCCESS;
}

ControlLoadStatus InputHandler::get_load_status() const { return load_status_; }
char InputHandler::get_up_key() const { return up_key_; }
char InputHandler::get_down_key() const { return down_key_; }
char InputHandler::get_left_key() const { return left_key_; }
char InputHandler::get_right_key() const { return right_key_; }
char InputHandler::get_ability_key() const { return ability_key_; }
char InputHandler::get_inventory_key() const { return inventory_key_; }
char InputHandler::get_display_key() const { return display_key_; }
char InputHandler::get_quit_key() const { return quit_key_; }
char InputHandler::get_save_key() const { return save_key_; }
char InputHandler::get_load_key() const { return load_key_; }

char InputHandler::read_char() const {
  struct termios oldt, newt;
  char ch;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  read(STDIN_FILENO, &ch, 1);
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return ch;
}

Command InputHandler::get_command() const {
  Command cmd;
  char ch = read_char();
  char lower_ch = to_lower(ch);
  bool is_upper = is_upper_char(ch);

  if (lower_ch == up_key_) {
    cmd.dy = -1;
    cmd.is_valid = true;
    cmd.max_steps = is_upper ? 0 : 1;
  } else if (lower_ch == down_key_) {
    cmd.dy = 1;
    cmd.is_valid = true;
    cmd.max_steps = is_upper ? 0 : 1;
  } else if (lower_ch == left_key_) {
    cmd.dx = -1;
    cmd.is_valid = true;
    cmd.max_steps = is_upper ? 0 : 1;
  } else if (lower_ch == right_key_) {
    cmd.dx = 1;
    cmd.is_valid = true;
    cmd.max_steps = is_upper ? 0 : 1;
  } else if (lower_ch == quit_key_) {
    cmd.is_quit = true;
  } else if (lower_ch == ability_key_) {
    cmd.is_ability = true;
  } else if (lower_ch == display_key_) {
    cmd.is_switch_display = true;
  } else if (lower_ch == inventory_key_) {
    cmd.is_use_item = true;
  } else if (lower_ch == save_key_) {
    cmd.is_save = true;
  } else if (lower_ch == load_key_) {
    cmd.is_load = true;
  }

  return cmd;
}

int InputHandler::get_int_input(int min, int max,
                                const std::string& prompt) const {
  int value;
  if (!prompt.empty()) {
    std::cout << prompt;
  }
  std::cin >> value;
  while (std::cin.fail() || value < min || value > max) {
    std::cin.clear();
    std::cin.ignore(kMaxIgnoreChars, '\n');
    std::cout << "Некорректный ввод! " << prompt;
    std::cin >> value;
  }
  std::cin.ignore(kMaxIgnoreChars, '\n');
  return value;
}