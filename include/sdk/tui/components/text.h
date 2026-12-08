#ifndef SDK_TUI_COMPONENTS_TEXT_H
#define SDK_TUI_COMPONENTS_TEXT_H

#include <iostream>

#include "sdk/tui/component.h"


namespace sdk::tui
{
  

class text : public component
{
private:
  
  std::string &content_;

public:

  text(std::string &content);
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_COMPONENTS_TEXT_H