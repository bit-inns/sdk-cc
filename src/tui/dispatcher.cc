#include "sdk/tui/dispatcher.h"

#include "sdk/tui/component.h"

namespace sdk::tui
{

  
dispatcher *dispatcher::instance() { 
  static dispatcher *r = new dispatcher();
  return r; 
}

dispatcher::dispatcher() : root_(nullptr) {}

void dispatcher::add_event(event &&e) {
  {
    std::lock_guard lock(mtx_);
    events_.push_back(std::move(e));
  }
}

void dispatcher::add_event(const event &e) {
  {
    std::lock_guard lock(mtx_);
    events_.push_back(e);
  }
}

void dispatcher::dispatch() {
  if (!root_) return;
  {
    std::lock_guard lock(mtx_);
    for (size_t i = 0; i < events_.size(); ++i) { 
      root_->on_event(events_.front()); 
      events_.pop_front();
    }
  }
}

void dispatcher::bind_root_component(component *root) { root_ = root; }

void dispatcher::bind_shortcut(event e, std::function<void()> cb) { shortcuts_[e] = cb; }
  

} // namespace sdk::tui