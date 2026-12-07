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
  /// @brief used to wakeup blocking thread
  int extra_fds_[2]; 

  std::string buffer_;

public:

  parser();

  ~parser() = default;

  void wait();

  inline std::string &buffer() { return buffer_; }

private:

  static event parse(std::string_view bytes);
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_PARSER_H