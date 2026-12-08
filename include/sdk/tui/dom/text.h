#ifndef SDK_TUI_DOM_TEXT_H
#define SDK_TUI_DOM_TEXT_H

#include <string>
#include <string_view>

#include "sdk/tui/node.h"


namespace sdk::tui::dom
{


struct text : node
{
  std::string &s_;

  text(std::string &s);

  std::string_view to_string() const override;
};


} // namespace sdk::tui::dom


#endif // #ifndef SDK_TUI_DOM_TEXT_H