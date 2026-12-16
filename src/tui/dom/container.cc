#include "sdk/tui/dom/container.h"

#include "sdk/tui/layout.h"


namespace sdk::tui::dom
{
  

  namespace impl
  {


  static constexpr std::string_view border_char[6][6] {
    /// Top left, top right, bottom left, bottom right, horizontal, vertical
    {"\u250C",    "\u2510",  "\u2514",    "\u2518",     "\u2500",   "\u2502"}, /// light
    {"\u250F",    "\u2513",  "\u2517",    "\u251B",     "\u254D",   "\u254F"}, /// dashed
    {"\u250F",    "\u2513",  "\u2517",    "\u251B",     "\u2501",   "\u2503"}, /// heavy
    {"\u2554",    "\u2557",  "\u255A",    "\u255D",     "\u2550",   "\u2551"}, /// double_line
    {"\u256D",    "\u256E",  "\u2570",    "\u256F",     "\u2500",   "\u2502"}, /// rounded
    {" ",         " ",       " ",         " ",          " ",        " "},      /// none
  };


  /**
   * Draw the border straight line
   * @param f true if horizontal, false if vertial
   */
  static void line(std::string &s, border::type t, bool f, int len) {
    for (int i = 0; i < len; ++i) {
      s += f ? impl::border_char[t][4] : impl::border_char[t][5];
      if (!f && i + 1 < len) s += "\033[1B\033[1D";
    }
  }

  static void corner(std::string &s, border::type t, border::pos p) {
    s += impl::border_char[t][static_cast<int>(p)];
  }


  } // namespace impl




  

} // namespace sdk::tui::dom