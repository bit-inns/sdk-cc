#ifndef SDK_TUI_COMPONENTS_CONTAINER_H
#define SDK_TUI_COMPONENTS_CONTAINER_H

#include <cstdint>
#include <string>

#include "sdk/tui/component.h"
#include "sdk/tui/style.h"


namespace sdk::tui
{


class hbox : public component
{
public:
  
  hbox();
};


class vbox : public component
{
public:
  
  vbox();
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_COMPONENTS_CONTAINER_H