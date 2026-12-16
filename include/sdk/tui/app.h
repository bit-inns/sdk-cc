#ifndef SDK_TUI_APP_H
#define SDK_TUI_APP_H

#include <atomic>

#include "sdk/tui/component.h"
#include "sdk/tui/dispatcher.h"
#include "sdk/tui/event.h"
#include "sdk/tui/parser.h"
#include "sdk/tui/renderer.h"
#include "sdk/tui/terminal.h"


namespace sdk::tui
{


class app
{
private:

  static terminal *terminal_;
  
  static parser *parser_;
  static dispatcher *dispatcher_;
  static renderer *renderer_;

  std::atomic<bool> running_;

  int stdin_fd_;
  /// @brief the external pipe exposed, used to wake the stdin fd listener from 
  /// blocking state, common src include auto frame refresh, or user defined 
  /// tasks , etc.
  int wakeup_fds_[2];

  component *root_;

public:

  app();

  ~app();
  
  void bind_root_component(component *root);

  void start();

  void terminate();

  void force_terminate();

  /**
   * @brief Post event directly from app, allow user to automate the crtl 
   * process, such as move cursor, etc.
   */
  void post_event(const event &e);

private:

  void loop();

  void wakeup();
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_APP_H