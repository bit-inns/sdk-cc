#ifndef SDK_TUI_NODE_H
#define SDK_TUI_NODE_H

#include <vector>

#include "sdk/tui/canvas.h"
#include "sdk/tui/layout.h"
#include "sdk/tui/style.h"


namespace sdk::tui
{


struct node
{
  static inline int id_counter_ = 0;
  int id_;

  layout layout_;
  style style_;

  std::vector<node *> children_;

  /// @brief allow dispatcher to dispatch event to currently focused components
  /// through component::focused() { n_->focused_; }
  bool focused_;

  ~node() = default;

  virtual std::string_view to_string() const = 0;

protected:

  node() : id_(id_counter_++) {}
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_NODE_H