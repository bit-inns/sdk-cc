#include "sdk/tui/parser.h"

#include <chrono>
#include <fcntl.h>
#include <unistd.h>

#include "sdk/tui/macro.h"


namespace sdk::tui
{
  

parser *parser::instance() {
  static parser *r = new parser();
  return r;
}

parser::parser() : stdin_fd_(STDIN_FILENO), wakeup_fd_(-1) {}

parser::~parser() {
  
}

void parser::bind_wakeup_fd(int fd) { wakeup_fd_ = fd; }

void parser::wait_on_stdin() {
  fd_set fds;
  FD_ZERO(&fds);
  /// select will block until stdin and wakeup_fd_
  FD_SET(stdin_fd_, &fds);
  int max_fd = stdin_fd_;
  if (wakeup_fd_ >= 0) {
    FD_SET(wakeup_fd_, &fds);
    max_fd = std::max(max_fd, wakeup_fd_);
  }

  struct timeval tv;
  tv.tv_sec = 0;
  tv.tv_usec = 50000;

  int ready = select(max_fd+1, &fds, nullptr, nullptr, &tv);
  if (ready <= 0) return;
  if (wakeup_fd_ >= 0 && FD_ISSET(wakeup_fd_, &fds)) {
    
  }
  if (FD_ISSET(stdin_fd_, &fds)) {
    char c;
    while (read(stdin_fd_, &c, 1) == 1) { buffer_ += c; }
  }
  if (stdin_fd_ < 0 || !FD_ISSET(stdin_fd_, &fds)) return;

  /// if select timeout
  if (buffer_.empty()) return;
  if (buffer_ == "\x1B") {
    dispatcher_->add_event(event::kb_escape);
  } else if (buffer_.front() != '\x1B') {
    dispatcher_->add_event(event::character("\uFFFD"));
  }
  buffer_.clear();
}

event parser::parse(std::string_view bytes) {

}


} // namespace sdk::tui