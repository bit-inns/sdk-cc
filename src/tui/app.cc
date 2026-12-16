#include "sdk/tui/app.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>
#ifdef _WIN32
/// Todo: add windows compat
#elif defined(__linux__) || defined(__APPLE__)
#include <fcntl.h>
#include <unistd.h>
#endif // #ifdef _WIN32


namespace sdk::tui
{


app::app() : root_(nullptr) {
  stdin_fd_ = STDIN_FILENO;
  if (pipe(wakeup_fds_) < 0) { wakeup_fds_[0] = wakeup_fds_[1] = -1; }
  
  dispatcher_ = dispatcher::instance();

  parser_ = parser::instance();
  parser_->bind_stdin_fd(stdin_fd_);
  parser_->bind_wakeup_fd(wakeup_fds_[0]);
  parser_->bind_dispatcher(dispatcher_);
  
  renderer_ = renderer::instance();

  terminal_ = terminal::instance();
}

app::~app() { terminate(); }

void app::start() {
  if (!root_) {
    std::cerr << "root component not bounded" << std::endl;
    return;
  }
  terminal_->install(stdin_fd_);
}

void app::terminate() {
  terminal_->uninstall(stdin_fd_);
  if (wakeup_fds_[0] >= 0) { close(wakeup_fds_[0]); wakeup_fds_[0] = -1; }
  if (wakeup_fds_[1] >= 0) { close(wakeup_fds_[1]); wakeup_fds_[1] = -1; }
}

void app::force_terminate() {
  running_ = false;
  wakeup();
}

void app::post_event(const event &e) {
  dispatcher_->add_event(e);
  wakeup();
}

void app::loop() {
  using namespace std::chrono;
  static constexpr auto fv = milliseconds(frame_rate);

  auto f = steady_clock::now();
  while (running_) {
    f += fv;
    auto now = steady_clock::now();
    if (f > now) {
      std::this_thread::sleep_for(f - now);
    } else {
      f = now;
      renderer_->render(root_->n_);
    }
  }
}

void app::wakeup() {
  if (wakeup_fds_[1] >= 0) {
    char c = 1;
    write(wakeup_fds_[1], &c, 1);
  } else return;
}


} // namespace sdk::tui