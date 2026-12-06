#ifndef SDK_TUI_LAYOUT_H
#define SDK_TUI_LAYOUT_H


namespace sdk::tui
{


enum class direction
{
  up, down, left, right
};


struct flow
{
  int gap_;
  direction direction_;
};


struct flex
{
  direction direction_;
};


struct grid
{
  int dimx_;
  int dimy_;
};


struct layout
{
  union type
  {
    flow flow_;
    flex flex_;
    grid grid_;
  };

  type type_;
  direction direction_ = direction::down;
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_LAYOUT_H