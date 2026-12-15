#ifndef SDK_TUI_CANVAS_H
#define SDK_TUI_CANVAS_H

#include <cstdint>
#include <string>

#include "sdk/tui/macro.h"
#include "sdk/tui/node.h"
#include "sdk/tui/style.h"
#include "sdk/tui/terminal.h"


namespace sdk::tui
{
  

struct cell
{
  uint8_t      hyperlink_        = 0;
  std::string  character_        = "";
  font         font_             = {};
  utils::color background_color_ = utils::color::default_value;
  utils::color foreground_color_ = utils::color::default_value;
};


struct box
{
  int x_min_ = 0;
  int x_max_ = 0;
  int y_min_ = 0;
  int y_max_ = 0;

  /**
   * @return the biggest box contained in both |a| and |b|.
   */
  static box calc_intersection(box a, box b);
  
  /**
   * @return the smallest box containing both |a| and |b|.
   */
  static box calc_union(box a, box b);

  void shift(int x, int y);

  inline bool contain(int x, int y) const { return x_min_ <= x && x_max_ >= x && y_min_ <= y && y_max_ >= y; }
  
  inline bool is_empty() const { return x_min_ > x_max_ || y_min_ > y_max_; }
  
  bool operator==(const box &other) const = default;

  bool operator!=(const box &other) const { return !operator==(other); }
};


/// @brief This stores the painting state of the app, and render use this.to_string() to render between frames.
class screen
{
public:

  struct cursor
  {
    enum style : uint8_t
    {
      hidden = 0, block_blink, block, underline_blink, underline, bar_blink, bar 
    };

    int x_ = 0;
    int y_ = 0;
    style style_ = block;
  };

protected:

  int dimx_;
  int dimy_;

  node *root_;
  
  cursor cursor_;

public:

  screen();

  ~screen();

  std::string calc_string();
  std::string calc_string(const screen &old);

  inline int dimx() const { return dimx_; }
  inline int dimy() const { return dimy_; }
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_CANVAS_H