#ifndef SDK_TUI_TERMINAL_H
#define SDK_TUI_TERMINAL_H

#include <string>

#include "sdk/tui/color.h"


namespace sdk::tui
{
  

struct terminal_dim
{
  int dimx_;
  int dimy_;
};

terminal_dim fallback_size();

terminal_dim get_terminal_size();


struct terminal_info
{
  std::string term;
  std::string colorterm;
  std::string term_program;
  bool no_color = false;

  static terminal_info from_environment();
  
  color::color_type color_support() const;
};


inline color::color_type color_support() {
  static const auto support = terminal_info::from_environment().color_support();
  return support;
}


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_TERMINAL_H