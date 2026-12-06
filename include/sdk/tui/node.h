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
  int id_;
  box box_;

  layout layout_;
  style style_;

  std::vector<node *> children_;
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_NODE_H