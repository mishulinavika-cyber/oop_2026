#ifndef VISUAL_STYLE_H
#define VISUAL_STYLE_H

#include <map>
#include <string>
#include <utility>

#include "DisplayMode.h"
#include "VisualLoadStatus.h"

enum class VisualEntity {
  PLAYER,
  ENEMY,
  ALLY,
  FACTORY,
  PASSABLE,
  IMPASSABLE,
  STATUS,
  UNKNOWN
};

struct EntityAppearance {
  char symbol = '?';
  std::string color = "default";
};

class VisualStyle {
 protected:
  std::map<std::pair<DisplayMode, VisualEntity>, EntityAppearance> styles_;
  VisualLoadStatus load_status_ = VisualLoadStatus::SUCCESS;

  VisualStyle() = default;
  std::string get_ansi_color(const std::string& color) const;
  bool is_valid_color(const std::string& color) const;

 public:
  virtual ~VisualStyle() = default;

  const std::map<std::pair<DisplayMode, VisualEntity>, EntityAppearance>&
  get_styles() const;

  VisualLoadStatus get_load_status() const;
  std::string get_styled_token(DisplayMode mode, VisualEntity entity,
                               int width) const;
  std::string get_custom_token(DisplayMode mode, VisualEntity entity,
                               char custom_symbol, int width) const;
};

#endif