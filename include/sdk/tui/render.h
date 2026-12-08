#ifndef SDK_TUI_RENDERER_H
#define SDK_TUI_RENDERER_H

#include <string>
#include <string_view>
#include <unordered_map>

#include "sdk/tui/canvas.h"
#include "sdk/tui/node.h"
#include "sdk/tui/style.h"
#include "sdk/tui/utils/color.h"


namespace sdk::tui
{


struct instruction_set
{
  static constexpr std::string_view clear_       = "\033[2J\033[H";

  static constexpr std::string_view reset_style_ = "\033[0m";

  /// cursor

  static constexpr std::string_view show_cursor_ = "\033[?25h";
  static constexpr std::string_view hide_cursor_ = "\033[?25l";
  static void move_cursor(std::string &s, bool f, int r, int c);

  /// border

  enum class border_pos
  {
    top_left = 0, top_right, bottom_left, bottom_right, horizontal, vertical
  };

  static void line(std::string &s, border::type t, bool f, int len);
  static void corner(std::string &s, border::type t, instruction_set::border_pos p);

  /// font
  
  static constexpr std::string_view bold_on_     = "\033[1m";
  static constexpr std::string_view bold_off_    = "\033[22m";

  /// color
  
  static void set_background(std::string &s, const utils::color &c);
  static void set_foreground(std::string &s, const utils::color &c);
};


class renderer
{
public:

  static renderer *instance();

private:

  /// @brief store the screen in renderer, so later renderer can update state, 
  /// like update_focus, rerender, etc.
  screen old_;
  bool updated_;

  std::unordered_map<int, node *> dom_;

public:

  renderer() {};

  void render(component *root);
  
  /**
   * Render the new dom tree, by comparing the previous screen state and the new
   * screen state, and construct the string to be written to std::cout.
   */
  void render(node *root);

  void write(const std::string_view str, bool f) const;

  void clear();

  void show_cursor();
  
  void hide_cursor();

  void move_cursor(bool f, int r, int c);
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_RENDERER_H