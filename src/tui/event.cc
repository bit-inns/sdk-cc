#include "sdk/tui/event.h"


namespace sdk::tui
{
  

event event::character(std::string_view input) {
  event e;
  e.type_ = event::type::character;
  e.input_ = std::string(input);
  return e;
}

event event::character(char c) {
  return event::character(std::string{c});
}

event event::special(std::string_view input) {
  event e;
  e.input_ = std::string(input);
  return e;
}

event event::special(std::initializer_list<char> input) {
  return event::special(std::string(input));
}

event event::mouse(std::string_view input, struct mouse mouse) {
  event e;
  e.type_ = event::type::mouse;
  e.input_ = std::string(input);
  e.data_.mouse_ = mouse;
  return e;
}

  
} // namespace sdk::tui