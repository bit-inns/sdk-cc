#ifndef SDK_TUI_NODE_H
#define SDK_TUI_NODE_H

#include <vector>

#include "sdk/tui/canvas.h"
#include "sdk/tui/style.h"


namespace sdk::tui
{


struct node
{
  static inline int id_counter_ = 0;
  int id_;

  /// @brief used to calculate the box position
  box box_;

  style style_;

  std::vector<node *> children_;

  virtual ~node() = default;

  virtual void render() const = 0;

protected:
  
  node() : id_(id_counter_++) {}
  node(const node &) = delete;
  
  node &operator=(const node &) = delete;
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_NODE_H