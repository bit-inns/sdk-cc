#ifndef SDK_TUI_LAYOUT_H
#define SDK_TUI_LAYOUT_H

#include <cstdint>


namespace sdk::tui
{


struct dimension
{
  static constexpr int automatic = -1;

  int width_  = automatic;
  int height_ = automatic;

  float width_p_  = automatic;
  float height_p_ = automatic;

  int min_width_  = 0;
  int min_height_ = 0;

  int max_width_  = INT_MAX;
  int max_height_ = INT_MAX;
};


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

  uint8_t sides_  = side::none;
  type type_      = type::light;
  bool automerge_ = true;

  constexpr bool has(side s) const noexcept { return (sides_ & s) != 0; }
};


struct alignment
{
  enum type : uint8_t
  {
    start, center, end
  };

  type x_ = type::start;
  type y_ = type::start;
};


enum class direction : uint8_t
{
  up, /// up means from bottom to top
  down, left, right, none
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
  struct flow
  {
    int gap_;
  };

  struct grid
  {
    int dimx_;
    int dimy_;
  };

  enum class type
  {
    flow, grid, flex
  };

  union data
  {
    flow flow_;
    grid grid_;
  };

  dimension dimension_;
  border border_;
  direction direction_;
  type type_;
  data data_;
  overflow overflow_;
  alignment alignment_;
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_LAYOUT_H