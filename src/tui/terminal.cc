#include "sdk/tui/terminal.h"

#include <cstdlib>
#include <sys/ioctl.h>
#include <unistd.h>


namespace sdk::tui
{
  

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


  namespace impl
  {


  static utils::color::color_type color_support_helper(const terminal_info& info) {
    if (info.no_color_ || info.term_ == "dumb") { return utils::color::color_type::palette1; }
    if (info.colorterm_ == "truecolor" || 
        info.colorterm_ == "24bit"     || 
        info.colorterm_.find("-direct") != std::string::npos
    ) {
      return utils::color::color_type::true_color;
    }
    if (info.term_.find("256color") != std::string::npos) { return utils::color::color_type::palette256; }
  }


  } // namespace impl


terminal *terminal::instance() {
  static terminal *r = new terminal();
  return r;
}

terminal_dim terminal::size() {
  struct winsize w;
  const int status = ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  if (w.ws_col == 0 || w.ws_row == 0 || status < 0) { return fallback_size(); }
  return terminal_dim{w.ws_col, w.ws_row};
}

utils::color::color_type terminal::color_support() {
  static utils::color::color_type res = impl::color_support_helper(info_);
  return res;
}

void terminal::install(int stdin_fd) {
  if (f_) return;
  /// if term_stdin_fd attached to terminal or pipe
  bool is_tty = isatty(stdin_fd);
  if (is_tty) {
    /// enter alternative screen
    std::fputs("\033[?1049h", stdout);
    /// hide cursor
    std::fputs("\033[?25l",   stdout);
    /// enable mouse events
    std::fputs("\033[?1003h", stdout);
    std::fputs("\033[?1006h", stdout);
    std::fflush(stdout);
    /// save the old state
    auto *old = new termios;
    if (tcgetattr(stdin_fd, old) == 0) {
      old_ = old;
      termios raw = *old;
      raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
      raw.c_iflag &= ~(IXON | ICRNL | BRKINT | INPCK | ISTRIP);
      raw.c_oflag &= ~(OPOST);
      raw.c_cflag |= (CS8);
      raw.c_cc[VMIN] = 0;
      raw.c_cc[VTIME] = 0;
      tcsetattr(stdin_fd, TCSAFLUSH, &raw);
    } else {
      delete old;
      old_ = nullptr;
    }
  } else { old_ = nullptr; }
  f_ = true;
}

void terminal::uninstall(int stdin_fd) {
  if (!f_) return;
  if (old_) {
    auto *old = old_;
    tcsetattr(stdin_fd, TCSAFLUSH, old);
    delete old;
    old_ = nullptr;
  }
  f_ = false;
}

terminal_dim terminal::fallback_size() {
#if defined(__EMSCRIPTEN__)
  constexpr int fallback_width = 140;
  constexpr int fallback_height = 43;
#else
  constexpr int fallback_width = 80;
  constexpr int fallback_height = 24;
#endif
  static terminal_dim res{fallback_width, fallback_height};
  return res;
}


} // namespace sdk::tui