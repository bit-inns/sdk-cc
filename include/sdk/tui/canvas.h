#ifndef SDK_TUI_CANVAS_H
#define SDK_TUI_CANVAS_H

#include <cstdint>
#include <string>
#include <vector>

#include "sdk/tui/style.h"


namespace sdk::tui
{
  

struct cell
{
  uint8_t     hyperlink_ = 0;
  std::string character_ = "";
  style       style_     = {};

  bool operator==(const cell &other) const;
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

  bool contain(int x, int y) const;
  
  bool is_empty() const;
  
  bool operator==(const box &other) const = default;
};


struct screen
{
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

  int dimx_;
  int dimy_;
  
  cursor cursor_;
  std::vector<std::vector<cell>> state_;

  screen();

  ~screen();

  cell &at(int x, int y);
  const cell &at(int x, int y) const;
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_CANVAS_H