#ifndef SDK_TUI_LAYOUT_H
#define SDK_TUI_LAYOUT_H

#include <cstdint>


namespace sdk::tui
{


struct border
{
  enum type : uint8_t
  {
    light, dashed, heavy, double_line, rounded
  };

  enum side : uint8_t
  {
    top    = 1 << 0,
    bottom = 1 << 1,
    left   = 1 << 2,
    right  = 1 << 3,
    none   = 0,
    all    = top | bottom | left | right
  };

  enum class pos
  {
    top_left = 0, top_right, bottom_left, bottom_right, horizontal, vertical
  };

  uint8_t sides_  = side::none;
  type type_      = type::light;
  bool automerge_ = true;

  constexpr bool has(side s) const noexcept;
};


enum class direction
{
  up, /// up means from bottom to top
  down, left, right
};


struct flow
{
  int gap_;
};


struct grid
{
  int dimx_;
  int dimy_;
};


struct overflow
{
  enum type
  {
    hidden, scrollable
  };

  type type_ = hidden;
};


struct layout
{
  enum class type
  {
    flow, grid, flex
  };

  union data
  {
    flow flow_;
    grid grid_;
  };

  border border_;

  type type_;
  data data_;
  direction direction_;
  overflow overflow_;

  /**
   * Explicitly specify the flow and grid data, and direction, border default to no border.
   */
  explicit layout(type t, data da, direction di);
  /**
   * Explicitly specify the flow and grid data, and direction, border, etc.
   */
  explicit layout(type t, data da, direction di, border b);
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_LAYOUT_H