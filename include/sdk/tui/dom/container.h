#ifndef SDK_TUI_DOM_CONTAINER_H
#define SDK_TUI_DOM_CONTAINER_H

#include <cstdint>
#include <string>

#include "sdk/tui/node.h"


namespace sdk::tui::dom
{


struct hbox : node
{
  hbox() : node() {}

  std::string_view to_string() const override;
};


struct vbox : node 
{
  vbox() : node() {}

  std::string_view to_string() const override;
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_DOM_CONTAINER_H