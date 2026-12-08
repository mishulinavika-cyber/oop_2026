#include "VisualStyle.h"

const std::map<std::pair<DisplayMode, VisualEntity>, EntityAppearance>&
VisualStyle::get_styles() const {
  return styles_;
}

bool VisualStyle::is_valid_color(const std::string& color) const {
  return color == "default" || color == "red" || color == "green" ||
         color == "yellow" || color == "blue" || color == "magenta" ||
         color == "cyan" || color == "white";
}

std::string VisualStyle::get_ansi_color(const std::string& color) const {
  if (color == "red") return "\033[31m";
  if (color == "green") return "\033[32m";
  if (color == "yellow") return "\033[33m";
  if (color == "blue") return "\033[34m";
  if (color == "magenta") return "\033[35m";
  if (color == "cyan") return "\033[36m";
  if (color == "white") return "\033[37m";
  return "";
}

VisualLoadStatus VisualStyle::get_load_status() const { return load_status_; }

std::string VisualStyle::get_styled_token(DisplayMode mode, VisualEntity entity,
                                          int width) const {
  auto it = styles_.find({mode, entity});
  char sym = (it != styles_.end()) ? it->second.symbol : '?';
  return get_custom_token(mode, entity, sym, width);
}

std::string VisualStyle::get_custom_token(DisplayMode mode, VisualEntity entity,
                                          char custom_symbol, int width) const {
  auto it = styles_.find({mode, entity});
  std::string color = (it != styles_.end()) ? it->second.color : "default";

  std::string padded(1, custom_symbol);
  while (static_cast<int>(padded.length()) < width) {
    padded += " ";
  }

  std::string ansi = get_ansi_color(color);
  if (ansi.empty()) {
    return padded;
  }
  return ansi + padded + "\033[0m";
}