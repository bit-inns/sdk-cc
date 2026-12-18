#ifndef SDK_TUI_COMPONENT_H
#define SDK_TUI_COMPONENT_H

#include <vector>
#include <functional>
#include <unordered_map>

#include "sdk/tui/dom/node.h"
#include "sdk/tui/event.h"
#include "sdk/tui/layout.h"
#include "sdk/tui/style.h"


namespace sdk::tui
{


class component 
{
public:

  struct state
  {
    /// @brief used to determine where to dispatch event
    bool focused_ = false;
    bool hovered_ = false;
  };

protected:
  
  dom::node *n_;

  std::vector<component *> children_;

  state state_;
  std::unordered_map<event::type, std::function<void(const event &e)>> handlers_;

public:
  
  void set_style(style s);

  void set_layout(layout l);
  
  /**
   * @brief The component allows user to define event handler based on the event type
   */
  void bind_event_handler(event::type t, std::function<void(const event &e)> cb);

  /**
   * @brief The parent should first propergate the event to the children, and capture the return val to determine if 
   * it should be executed within.
   * @param ev 
   * @return true if the event is handled already
   * @invariant each node should only have one focused child
   */ 
  bool on_event(const event &e);

protected:

  void add(component *c);
  
  void detach_all();

protected:

  component() = default;

  virtual ~component() = default;

  component(component&&) = delete;
  component& operator=(component&&) = delete;
  
  component(const component&) = delete;
  component& operator=(const component&) = delete;

  void rerender() const;
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_COMPONENT_H