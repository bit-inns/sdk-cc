#include "sdk/tui/components/input.h"

#include "sdk/tui/dom/container.h"
#include "sdk/tui/dom/text.h"


namespace sdk::tui::components
{
  
  
input::input() : input("") {}

input::input(std::string_view placeholder) : placeholder_(placeholder) { 
  n_ = new dom::hbox();
  n_->children_.emplace_back(new dom::text(content_));

  component::bind_event_handler(event::type::character, [&](const event &e) -> void {
    if (e == event::kb_delete) {
      content_.pop_back();
    } else if (e.type_ == event::type::character) {
      content_.append(e.input_);
    } else { return; }
  });
}




} // namespace sdk::tui::components