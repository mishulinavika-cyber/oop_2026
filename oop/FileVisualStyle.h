#ifndef FILE_VISUAL_STYLE_H
#define FILE_VISUAL_STYLE_H

#include <string>

#include "VisualStyle.h"

class FileVisualStyle : public VisualStyle {
 private:
  bool parse_mode(const std::string& str, DisplayMode& out_mode) const;
  bool parse_entity(const std::string& str, VisualEntity& out_entity) const;

 public:
  explicit FileVisualStyle(const std::string& filename = "visual.txt");
  bool load_from_file(const std::string& filename);
};

#endif
