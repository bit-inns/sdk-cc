#ifndef SDK_TUI_COMPONENT_H
#define SDK_TUI_COMPONENT_H

#include <vector>
#include <unordered_map>

#include "sdk/tui/dispatcher.h"
#include "sdk/tui/event.h"
#include "sdk/tui/node.h"
#include "sdk/tui/layout.h"
#include "sdk/tui/style.h"
#include "sdk/tui/render.h"


namespace sdk::tui
{


class component 
{
private:

  /// allow dispatcher to call on_event() on root component
  friend dispatcher;

protected:
  
  node *n_;

  std::vector<component *> children_;

  std::unordered_map<event::type, std::function<void(const event &e)>> handlers_;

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

  void on_focus_(std::function<void(const event &e)> cb);

  void on_hover_(std::function<void(const event &e)> cb);
  
  void bind_event_handler(event::type t, std::function<void(const event &e)> cb);

protected:

  component() = default;

  void rerender() const;
  
  bool focused() const;

  /**
   * @brief The parent should first propergate the events to the children, and 
   * capture the return val to determine if it should be executed within.
   * @param ev 
   * @return true if the events are properly handled
   */ 
  bool on_event(const event &e);
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_COMPONENT_H