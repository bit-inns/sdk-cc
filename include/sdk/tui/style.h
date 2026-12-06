#ifndef SDK_TUI_STYLE_H
#define SDK_TUI_STYLE_H

#include <cstdint>

#include "sdk/tui/utils/color.h"


namespace sdk::tui
{


struct border
{
  enum type : uint8_t
  {
    light, dashed, heavy, double_line, rounded, none,
  };

  type type_      = none;
  bool automerge_ = true;
};


struct color
{
  utils::color foreground_ = utils::color::default_value;
  utils::color background_ = utils::color::default_value;
};


struct font
{
  bool blink_             : 1 = false;
  bool bold_              : 1 = false;
  bool dim_               : 1 = false;
  bool italic_            : 1 = false;
  bool inverted_          : 1 = false;
  bool underlined_        : 1 = false;
  bool underlined_double_ : 1 = false;
  bool strikethrough_     : 1 = false;
};


struct overflow
{
  enum type
  {
    hidden, scrollable
  };

  type type_ = hidden;
};


struct style
{
  int      min_x_    = 0;
  int      min_y_    = 0;
  border   border_   = {};
  font     font_     = {};
  color    color_    = {};
  overflow overflow_ = {};
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_STYLE_H