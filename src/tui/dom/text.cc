#include "sdk/tui/dom/text.h"


namespace sdk::tui::dom
{


text::text(std::string &s) : node(), s_(s) {}

std::string_view text::to_string() const { return default_content(s_); }

  
} // namespace sdk::tui::dom