#ifndef COMMAND_H
#define COMMAND_H

struct Command {
  int dx = 0;
  int dy = 0;
  int max_steps = 0;  // 0 = макс. скорость, 1 = одинарный шаг
  bool is_valid = false;
  bool is_quit = false;
  bool is_ability = false;
  bool is_switch_display = false;
  bool is_use_item = false;
  bool is_save = false;
  bool is_load = false;
};

#endif