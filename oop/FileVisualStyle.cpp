#include "FileVisualStyle.h"

#include <cctype>
#include <fstream>
#include <sstream>

#include "DefaultVisualStyle.h"

FileVisualStyle::FileVisualStyle(const std::string& filename) {
  styles_ = DefaultVisualStyle().get_styles();
  if (!filename.empty()) {
    load_from_file(filename);
  }
}

bool FileVisualStyle::parse_mode(const std::string& str,
                                 DisplayMode& out_mode) const {
  if (str == "NORMAL") {
    out_mode = DisplayMode::NORMAL;
    return true;
  }
  if (str == "ENEMY_HIGHLIGHT") {
    out_mode = DisplayMode::ENEMY_HIGHLIGHT;
    return true;
  }
  if (str == "IMPASSABLE_HIGHLIGHT") {
    out_mode = DisplayMode::IMPASSABLE_HIGHLIGHT;
    return true;
  }
  if (str == "STATUS_HIGHLIGHT") {
    out_mode = DisplayMode::STATUS_HIGHLIGHT;
    return true;
  }
  return false;
}

bool FileVisualStyle::parse_entity(const std::string& str,
                                   VisualEntity& out_entity) const {
  if (str == "PLAYER") {
    out_entity = VisualEntity::PLAYER;
    return true;
  }
  if (str == "ENEMY") {
    out_entity = VisualEntity::ENEMY;
    return true;
  }
  if (str == "ALLY") {
    out_entity = VisualEntity::ALLY;
    return true;
  }
  if (str == "FACTORY") {
    out_entity = VisualEntity::FACTORY;
    return true;
  }
  if (str == "PASSABLE") {
    out_entity = VisualEntity::PASSABLE;
    return true;
  }
  if (str == "IMPASSABLE") {
    out_entity = VisualEntity::IMPASSABLE;
    return true;
  }
  if (str == "STATUS") {
    out_entity = VisualEntity::STATUS;
    return true;
  }
  if (str == "UNKNOWN") {
    out_entity = VisualEntity::UNKNOWN;
    return true;
  }
  return false;
}

bool FileVisualStyle::load_from_file(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    styles_ = DefaultVisualStyle().get_styles();
    load_status_ = VisualLoadStatus::FILE_NOT_FOUND;
    return false;
  }

  auto temp_styles = styles_;
  std::string line;

  while (std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (!line.empty() && line[0] != '#') {
      std::istringstream iss(line);
      std::string mode_str, entity_str, symbol_str, color_str, extra;
      DisplayMode mode;
      VisualEntity entity;

      if (!(iss >> mode_str >> entity_str >> symbol_str >> color_str) ||
          (iss >> extra)) {
        load_status_ = VisualLoadStatus::INVALID_FORMAT;
        return false;
      }
      if (!parse_mode(mode_str, mode)) {
        load_status_ = VisualLoadStatus::UNKNOWN_MODE;
        return false;
      }
      if (!parse_entity(entity_str, entity)) {
        load_status_ = VisualLoadStatus::UNKNOWN_ENTITY;
        return false;
      }
      if (symbol_str.length() != 1 ||
          !std::isprint(static_cast<unsigned char>(symbol_str[0]))) {
        load_status_ = VisualLoadStatus::INVALID_SYMBOL;
        return false;
      }
      if (!is_valid_color(color_str)) {
        load_status_ = VisualLoadStatus::UNKNOWN_COLOR;
        return false;
      }

      temp_styles[{mode, entity}] = {symbol_str[0], color_str};
    }
  }

  styles_ = temp_styles;
  load_status_ = VisualLoadStatus::SUCCESS;
  return true;
}