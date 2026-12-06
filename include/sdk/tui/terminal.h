#ifndef SDK_TUI_TERMINAL_H
#define SDK_TUI_TERMINAL_H

#include <string>
#include <termios.h>

#include "sdk/tui/utils/color.h"


namespace sdk::tui
{
  

struct terminal_dim
{
  int dimx_;
  int dimy_;
};


struct terminal_info
{
  std::string term_;
  std::string colorterm_;
  std::string term_program_;
  bool no_color_ = false;

  static terminal_info from_environment();
};


class terminal
{
private:

  static const terminal_info info_;

public:

  static terminal *instance();

  static terminal_dim size();

  static utils::color::color_type color_support();

private:

  bool f_ = false;
  termios *old_ = nullptr;

public:

  void install(int stdin_fd);

  void uninstall(int stdin_fd);

private:

  static terminal_dim fallback_size();
};

const terminal_info terminal::info_ = terminal_info::from_environment();


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_TERMINAL_H