#ifndef SDK_TUI_DOM_CONTAINER_H
#define SDK_TUI_DOM_CONTAINER_H

#include <cstdint>
#include <string>

#include "sdk/tui/layout.h"
#include "sdk/tui/node.h"


namespace sdk::tui::dom
{


struct container : node
{
  layout layout_;

  bool focused_;
  bool hovered_;

  container();

  virtual void render() const = 0;
};


struct hbox : container
{
  layout layout_;

  hbox();

  void render() const override;
};


struct vbox : container 
{
  layout layout_;
  
  vbox();

  void render() const override;
};


} // namespace sdk::tui::dom


#endif // #ifndef SDK_TUI_DOM_CONTAINER_H