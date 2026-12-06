#ifndef SDK_TUI_COMPONENT_H
#define SDK_TUI_COMPONENT_H

#include <vector>

#include "sdk/tui/event.h"
#include "sdk/tui/layout.h"
#include "sdk/tui/style.h"
#include "sdk/tui/render.h"


namespace sdk::tui
{


class component 
{

  friend renderer;

protected:
  
  node *n_;
  bool in_render_ = false;

public:

  ~component() = default;

  component(component&&) = delete;
  component& operator=(component&&) = delete;
  
  component(const component&) = delete;
  component& operator=(const component&) = delete;

  void add(component *child);

  void detach_all();

  void set_style(style s);

  void set_layout(layout l);

protected:

  component() : n_{}, in_render_(false) {}

  inline void rerender() { renderer::instance()->render(n_); }
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_COMPONENT_H