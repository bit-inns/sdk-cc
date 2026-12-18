#ifndef SDK_TUI_COMPONENTS_CONTAINER_H
#define SDK_TUI_COMPONENTS_CONTAINER_H

#include "sdk/tui/component.h"


namespace sdk::tui
{


class container : public component
{
protected:

  container();

public:

  using component::add;

  using component::detach_all;
};


class hbox : public container
{
public:

  hbox();
};


class vbox : public container
{
public:
  
  vbox();
};


class gridbox : public container
{
public:

  gridbox();
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_COMPONENTS_CONTAINER_H