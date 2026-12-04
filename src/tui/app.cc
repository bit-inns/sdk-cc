#include "sdk/tui/app.h"

#include <algorithm>
#include <chrono>
#include <thread>
#include <unistd.h>


namespace sdk::tui
{


app::app() {
  terminal_dim td = get_terminal_size();
  if (pipe(wakeup_fds_) < 0) {
    wakeup_fds_[0] = wakeup_fds_[1] = -1;
  }
  term_stdin_fd_ = STDIN_FILENO;
}

app::~app() {
  if (term_installed_) uninstall_terminal();
  if (wakeup_fds_[0] >= 0) { close(wakeup_fds_[0]); wakeup_fds_[0] = -1; }
  if (wakeup_fds_[1] >= 0) { close(wakeup_fds_[1]); wakeup_fds_[1] = -1; }
}

void app::start() {
  install_terminal();

  auto next_frame = std::chrono::steady_clock::now();
  static constexpr auto frame_interval = std::chrono::milliseconds(frame_rate);

  while (running_) {
    next_frame += frame_interval;
    auto now = std::chrono::steady_clock::now();
    if (next_frame > now) {
      std::this_thread::sleep_for(next_frame - now);
    } else {
      next_frame = now;
    }
  }

  uninstall_terminal();
}

void app::terminate() {
  
}

void app::force_terminate() {

}

void app::wait_event(event e) {
  fd_set fds;
  FD_ZERO(&fds);
  FD_SET(term_stdin_fd_, &fds);
  int max_fd = term_stdin_fd_;
  if (wakeup_fds_[0] >= 0) {
    FD_SET(wakeup_fds_[0], &fds);
    max_fd = std::max(max_fd, wakeup_fds_[0]);
  }

  struct timeval tv;
  tv.tv_sec = 0;
  tv.tv_usec = 50000;

  int ready = select(max_fd+1, &fds, nullptr, nullptr, &tv);
  if (ready <= 0) return;
  if (wakeup_fds_[0] >= 0 && FD_ISSET(wakeup_fds_[0], &fds)) {

  }
  if (FD_ISSET(term_stdin_fd_, &fds)) {
    char c;
    while (read(term_stdin_fd_, &c, 1) == 1) { input_buffer_ += c; }
  }
}

void app::post_event(event e) {
  {
    std::lock_guard<std::mutex> lock(mtx_);
    events_.push_back(e);
  }
  if (wakeup_fds_[1] >= 0) {
    char c = 1;
    write(wakeup_fds_[1], &c, 1);
  }
}

void app::read_wakeup_pipe(int fd) {
  char buf[max_input_size];
  while (read(fd, buf, sizeof(buf)) > 0) {}
}

void app::render(component_base *cb) {
  if (frame_valid_) return;


}

void app::install_terminal() {
  if (term_installed_) return;
  /// if term_stdin_fd attached to terminal or pipe
  bool is_tty = isatty(term_stdin_fd_);
  if (is_tty) {
    std::fwrite("\033[?1049h", 1, 8, stdout);
    std::fwrite("\033[?25l", 1, 6, stdout);
    std::fflush(stdout);
    /// save the old state
    auto* old = new struct termios;
    if (tcgetattr(term_stdin_fd_, old) == 0) {
      saved_termios_ = old;
      struct termios raw = *old;
      raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
      raw.c_iflag &= ~(IXON | ICRNL | BRKINT | INPCK | ISTRIP);
      raw.c_oflag &= ~(OPOST);
      raw.c_cflag |= (CS8);
      raw.c_cc[VMIN] = 0;
      raw.c_cc[VTIME] = 0;
      tcsetattr(term_stdin_fd_, TCSAFLUSH, &raw);
    } else {
      delete old;
      saved_termios_ = nullptr;
    }
  } else {
    saved_termios_ = nullptr;
  }
  term_installed_ = true;
}


void app::uninstall_terminal() {
  if (!term_installed_) return;
  if (saved_termios_) {
    auto* old = saved_termios_;
    tcsetattr(term_stdin_fd_, TCSAFLUSH, old);
    delete old;
    saved_termios_ = nullptr;
  }
  term_installed_ = false;
}


} // namespace sdk::tui