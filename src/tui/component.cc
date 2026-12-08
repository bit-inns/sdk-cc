#include "sdk/tui/component.h"


namespace sdk::tui
{
  

void component::add(component *cb) { 
  n_->children_.push_back(cb->n_); 
  rerender();
}

void component::detach_all() { 
  n_->children_.clear(); 

}

void component::set_layout(layout l) {
  n_->layout_ = std::move(l);
  rerender();
}

void component::set_style(style s) {
  n_->style_ = std::move(s);
  rerender();
}

void component::rerender() const { renderer::instance()->render(n_); }

bool component::focused() const { return n_->focused_; }

void component::bind_event_handler(event::type t, std::function<void(const event &e)> cb) { 
  handlers_[t] = cb; 
}

bool component::on_event(const event &e) {
  for (int i = 0; i < children_.size(); ++i) {
    if (children_[i]->focused()) {
      if (children_[i]->on_event(e)) return true;
    }
  }
  auto ptr = handlers_.find(e.type_);
  if (ptr != handlers_.end()) { ptr->second(e); }
  return false;
}

  
} // namespace sdk::tui