#ifndef SDK_TUI_STYLE_H
#define SDK_TUI_STYLE_H

#include <cstdint>

#include "sdk/tui/utils/color.h"


namespace sdk::tui
{


struct color
{
  utils::color foreground_ = utils::color::default_value;
  utils::color background_ = utils::color::default_value;

  bool operator==(const color &other) const = default;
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

  bool operator==(const font &other) const = default;
};


struct style
{
  font  font_  = {};
  color color_ = {};

  bool operator==(const style &other) const = default;
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_STYLE_H