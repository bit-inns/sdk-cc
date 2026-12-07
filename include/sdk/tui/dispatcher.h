#ifndef SDK_TUI_DISPATCHER_H
#define SDK_TUI_DISPATCHER_H

#include <functional>
#include <mutex>
#include <deque>
#include <unordered_map>

#include "sdk/tui/event.h"


namespace sdk::tui
{


class component;


class dispatcher
{
public:

  static dispatcher *instance();

private:

  std::deque<event> events_;
  std::mutex mtx_;

  component *root_;

  /// @brief global shortcuts that does not go into components
  std::unordered_map<event, std::function<void()>> shortcuts_;

public:

  dispatcher();

  ~dispatcher() = default;

  void add_event(event &&e);
  void add_event(const event &e);

  void dispatch();

  /**
   * @brief The event will flow down from the root component, to ensure global 
   * events are handled properly, this should be called in app.init()
   */ 
  void bind_root_component(component *root);

  /**
   * @brief Bind the global shortcut, so these does not flow through components.
   */ 
  void bind_shortcut(event e, std::function<void()> cb);
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_DISPATCHER_H