#include "sdk/tui/dom/text.h"


namespace sdk::tui::dom
{


text::text(std::string &s) : node(), s_(s), is_secret_(false) {}

std::string text::to_string() const { 
  std::string res;
  instruction_set::set_style(res, style_);
  res += is_secret_ ? std::string(s_.size(), '*') : s_;
  return res;
}

  
} // namespace sdk::tui::dom