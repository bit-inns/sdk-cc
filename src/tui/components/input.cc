#include "sdk/tui/components/input.h"

#include "sdk/tui/dom/container.h"
#include "sdk/tui/dom/text.h"


namespace sdk::tui
{
  

input::input() : input("") {}

input::input(std::string_view placeholder) : input(placeholder, {false, false}) {}

input::input(std::string_view placeholder, input_style inst)
    : input_style_(inst), placeholder_(placeholder), content_(placeholder) {
  n_ = new dom::hbox();
  n_->children_.emplace_back(new dom::text(content_));

  /// todo : handle multiline

  bind_default_events();
}


void input::bind_default_events() {
  component::bind_event_handler(event::type::unknown, [this](const event &e) -> void {
    if (e == event::kb_delete) {
      
    }
    if (e == event::kb_backspace) {
      if (storage_.empty()) { return; }
      storage_.pop_back();
      content_.pop_back();
      if (storage_.empty()) { content_.append(placeholder_); }
      rerender();
    }
  });

  component::bind_event_handler(event::type::character, [this](const event &e) -> void {
    if (storage_.empty()) { content_.clear(); }
    storage_.append(e.input_);
    if (input_style_.is_secret_) {
      content_.append(e.input_.size(), '*');
    } else {
      content_.append(e.input_);
    }
    rerender();
  });
}


} // namespace sdk::tui