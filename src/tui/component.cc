#include "sdk/tui/component.h"

#include "sdk/tui/renderer.h"


namespace sdk::tui
{


void component::set_layout(layout l) {
  n_->layout_ = std::move(l);
  rerender();
}


void component::set_style(style s) {
  n_->style_ = std::move(s);
  rerender();
}


void component::rerender() const { renderer::instance()->invalidate(); }


void component::bind_event_handler(event::type t, std::function<void(const event &e)> cb) { 
  handlers_[t] = cb; 
}


bool component::on_event(const event &e) {
  for (int i = 0; i < children_.size(); ++i) {
    if (children_[i]->state_.focused_) {
      if (children_[i]->on_event(e)) return true;
    }
  }
  auto ptr = handlers_.find(e.type_);
  if (ptr != handlers_.end()) { 
    ptr->second(e); 
    return true;
  }
  return false;
}


void component::add(component *c) { 
  children_.push_back(c);
  n_->children_.push_back(c->n_); 
  rerender();
}


void component::detach_all() { 
  children_.clear();
  n_->children_.clear();
  rerender();
}


} // namespace sdk::tui