#include "sdk/tui/terminal.h"

#include <cstdlib>
#include <sys/ioctl.h>
#include <unistd.h>


namespace sdk::tui
{
  

terminal_dim fallback_size() {
#if defined(__EMSCRIPTEN__)
  constexpr int fallback_width = 140;
  constexpr int fallback_height = 43;
#else
  /// the terminal size in VT100 was 80x24
  constexpr int fallback_width = 80;
  constexpr int fallback_height = 24;
#endif
  static terminal_dim g_fallback_size{
    fallback_width,
    fallback_height,
  };
  return g_fallback_size;
}

terminal_dim get_terminal_size()  {
  struct winsize w;
  const int status = ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  if (w.ws_col == 0 || w.ws_row == 0 || status < 0) { return fallback_size(); }
  return terminal_dim{w.ws_col, w.ws_row};
}


terminal_info terminal_info::from_environment() {
  const auto read_env = [](const char* name) {
    const char* value = std::getenv(name);
    return value ? value : "";
  };
  const char* no_color = std::getenv("NO_COLOR");
  return {
    read_env("TERM"),
    read_env("COLORTERM"),
    read_env("TERM_PROGRAM"),
    no_color && *no_color,
  };
}


color::color_type terminal_info::color_support() const {
  if (no_color || term == "dumb") { return color::color_type::palette1; }
  if (colorterm == "truecolor" || colorterm == "24bit" || term.find("-direct") != std::string::npos) {
    return color::color_type::true_color;
  }
  if (term.find("256color") != std::string::npos) { return color::color_type::palette256; }
  return color::color_type::palette16;
}


} // namespace sdk::tui