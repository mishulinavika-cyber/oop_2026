#include "DefaultVisualStyle.h"

DefaultVisualStyle::DefaultVisualStyle() {
  const DisplayMode modes[4] = {
      DisplayMode::NORMAL, DisplayMode::ENEMY_HIGHLIGHT,
      DisplayMode::IMPASSABLE_HIGHLIGHT, DisplayMode::STATUS_HIGHLIGHT};

  for (DisplayMode mode : modes) {
    styles_[{mode, VisualEntity::PLAYER}] = {'P', "default"};
    styles_[{mode, VisualEntity::ENEMY}] = {'E', "default"};
    styles_[{mode, VisualEntity::ALLY}] = {'A', "default"};
    styles_[{mode, VisualEntity::FACTORY}] = {'F', "default"};
    styles_[{mode, VisualEntity::PASSABLE}] = {'.', "default"};
    styles_[{mode, VisualEntity::IMPASSABLE}] = {'#', "default"};
    styles_[{mode, VisualEntity::STATUS}] = {'S', "default"};
    styles_[{mode, VisualEntity::UNKNOWN}] = {'?', "default"};
  }

  styles_[{DisplayMode::ENEMY_HIGHLIGHT, VisualEntity::ENEMY}] = {'E', "red"};
  styles_[{DisplayMode::IMPASSABLE_HIGHLIGHT, VisualEntity::IMPASSABLE}] = {
      '#', "magenta"};
  styles_[{DisplayMode::STATUS_HIGHLIGHT, VisualEntity::STATUS}] = {'S',
                                                                    "blue"};
}
