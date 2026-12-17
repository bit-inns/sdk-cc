#ifndef SDK_TUI_DOM_CONTAINER_H
#define SDK_TUI_DOM_CONTAINER_H

#include <cstdint>
#include <string>

#include "sdk/tui/layout.h"
#include "sdk/tui/dom/node.h"


namespace sdk::tui::dom
{


class hbox : public node
{
public:

  /**
   * Default construct to flex right
   */
  hbox();
  hbox(layout l);

  requirement compute_requirement() const override;

  void render() const override;
};


class vbox : public node
{ 
public:

  vbox();
  vbox(layout l);

  requirement compute_requirement() const override;

  void render() const override;
};


class gridbox : public node
{
public:

  gridbox();

  requirement compute_requirement() const override;
  
  void render() const override;
};


} // namespace sdk::tui::dom


#endif // #ifndef SDK_TUI_DOM_CONTAINER_H