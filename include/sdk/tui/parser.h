#ifndef SDK_TUI_PARSER_H
#define SDK_TUI_PARSER_H

#include <string>

#include "sdk/tui/dispatcher.h"


namespace sdk::tui
{


class parser
{
public:

  static parser *instance();

private:

  dispatcher *dispatcher_;

  int stdin_fd_;
  int wakeup_fd_; 

  std::string buffer_;

public:

  parser();

  ~parser() = default;

  void parser::bind_stdin_fd(int fd) { stdin_fd_ = fd; }
  
  /**
   * @brief Inject the wakeup fd, so app can wake it up from other event sources.
   */
  void parser::bind_wakeup_fd(int fd) { wakeup_fd_ = fd; }

  void parser::bind_dispatcher(dispatcher *dispatcher) { dispatcher_ = dispatcher; }

  /**
   * @brief Use select to listen on stdin_fd_ and wakeup_fds_[0], and write to
   * buffer_ when user sends in stdin_fd_.
   */
  void wait_on_stdin();

  void wake();
  void wake(const event e);

  inline std::string &buffer() { return buffer_; }

private:

  static event parse(std::string_view bytes);
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_PARSER_H