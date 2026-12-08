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
  bool hovered_;

  ~node() = default;

  /**
   * @brief The parent default method for wrapping content in the styled 
   * terminal instruction like "\033[1;31m + content + \033[0m". The children 
   * should, if they need, impl specific styled content in to_string method.
   */
  std::string_view default_content(std::string_view content) const;

  virtual std::string_view to_string() const = 0;

protected:

  node() : id_(id_counter_++) {}
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_NODE_H