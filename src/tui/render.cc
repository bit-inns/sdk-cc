#include "sdk/tui/render.h"

#include <array>
#include <iostream>


namespace sdk::tui
{


  namespace impl
  {

    
  static void append_color(std::string &s, bool f, const utils::color &c)
  {
    s.append("\033[");
    switch (c.type_) {
      case utils::color::color_type::palette1:
        s.append(f ? "39" : "49");
        break;
      case utils::color::color_type::palette16: {
        const int index = c.red_;
        const int code = index < 8 ? 30 + index : 90 + (index - 8);
        s.append(std::to_string(code + (f ? 0 : 10)));
        break;
      }
      case utils::color::color_type::palette256:
        s.append(f ? "38;5;" : "48;5;");
        s.append(std::to_string(c.red_));
        break;
      case utils::color::color_type::true_color:
        s.append(f ? "38;2;" :  "48;2;");
        s.append(std::to_string(c.red_));
        s.push_back(';');
        s.append(std::to_string(c.green_));
        s.push_back(';');
        s.append(std::to_string(c.blue_));
        break;
    }
    s.push_back('m');
  }

  static constexpr std::string_view border_char[6][6] {
    /// Top left, top right, bottom left, bottom right, horizontal, vertical
    {"\u250C",    "\u2510",  "\u2514",    "\u2518",     "\u2500",   "\u2502"}, // light
    {"\u250F",    "\u2513",  "\u2517",    "\u251B",     "\u254D",   "\u254F"}, // dashed
    {"\u250F",    "\u2513",  "\u2517",    "\u251B",     "\u2501",   "\u2503"}, // heavy
    {"\u2554",    "\u2557",  "\u255A",    "\u255D",     "\u2550",   "\u2551"}, // double_line
    {"\u256D",    "\u256E",  "\u2570",    "\u256F",     "\u2500",   "\u2502"}, // rounded
    {" ",         " ",       " ",         " ",          " ",        " "},      // none
  };


  } // namespace impl


void instruction_set::move_cursor(std::string &s, bool f, int r, int c) {
  if (f) {
    s += "\033[";
    s += std::to_string(r+1);
    s += ';';
    s += std::to_string(c+1);
    s += 'H';
  } else {
    if (r != 0) {
      s += "\033[";
      s += std::to_string(std::abs(r));
      s += r > 0 ? 'B' : 'A';
    }
    if (c != 0) {
      s += "\033[";
      s += std::to_string(std::abs(c));
      s += c > 0 ? 'C' : 'D';
    }
  }
}

void instruction_set::line(std::string &s, border::type t, bool f, int len) {
  for (int i = 0; i < len; ++i) {
    s += f ? impl::border_char[t][4] : impl::border_char[t][5];
    if (!f && i + 1 < len) s += "\033[1B\033[1D";
  }
}

void instruction_set::corner(std::string &s, border::type t, instruction_set::border_pos p) {
  s += impl::border_char[t][static_cast<int>(p)];
}

void instruction_set::set_background(std::string &s, const utils::color &c) { impl::append_color(s, false, c); }

void instruction_set::set_foreground(std::string &s, const utils::color &c) { impl::append_color(s, true, c); }


renderer *renderer::instance() {
  static renderer *r = new renderer();
  return r;
}

void renderer::render(node *root) {
  if (!updated_) return;
  write(root->to_string(), true);
}

void renderer::write(const std::string_view s, bool f) const {
  std::cout << s;
  if (f) std::cout << std::flush;
}

void renderer::clear() { write(instruction_set::clear_, true); }

void renderer::show_cursor() { write(instruction_set::show_cursor_, true); }

void renderer::hide_cursor() { write(instruction_set::hide_cursor_, true); }

void renderer::move_cursor(bool f, int r, int c) {
  std::string s;
  instruction_set::move_cursor(s, f, r, c);
  write(s, true);
}

  
} // namespace sdk::tui