#ifndef SDK_TUI_APP_H
#define SDK_TUI_APP_H

#include <atomic>
#include <mutex>
#include <termios.h>

#include "component.h"
#include "event.h"
#include "macro.h"
#include "render.h"
#include "terminal.h"


namespace sdk::tui
{


class app
{
private:

  std::atomic<bool> running_;

  std::vector<event> events_;
  std::mutex mtx_;

  std::string input_buffer_;

  bool frame_valid_ = false;

public:

  static void read_wakeup_pipe(int fd);

public:

  app();

  ~app();

  void start();

  void terminate();

  void force_terminate();

  void wait_event(event e);

  void post_event(event e); 

private:

  int wakeup_fds_[2];

  int term_stdin_fd_ = 0;
  bool term_installed_;

  struct termios *saved_termios_;

private:

  void render(component_base *root);

  void install_terminal();

  void uninstall_terminal();
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_APP_H