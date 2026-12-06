#ifndef SDK_TUI_EVENT_H
#define SDK_TUI_EVENT_H

#include <cstdint>
#include <string>
#include <string_view>


namespace sdk::tui
{


struct event
{
  struct cursor 
  {
    int x_ = 0;
    int y_ = 0;
  };

  struct mouse
  {
    enum button : uint8_t
    {
      left        = 0,
      middle      = 1,
      right       = 2,
      none        = 3,
      wheel_up    = 4,
      wheel_down  = 5,
      wheel_left  = 6,  /// Supported terminal only.
      wheel_right = 7,  /// Supported terminal only.
    };

    enum motion : uint8_t
    {
      released = 0,
      pressed  = 1,
      moved    = 2,
    };

    button button_ = button::none;
    motion motion_ = motion::pressed;

    bool shift_   = false;
    bool meta_    = false;
    bool control_ = false;

    int x_ = 0;
    int y_ = 0;
  };

  enum class type : uint8_t 
  {
    unknown, 
    character, 
    mouse, 
    cursor_position, cursor_shape
  };

  typedef union {
    struct mouse mouse_;
    struct cursor cursor_;
    int cursor_shape_;
    int terminal_version_;
  } data;

  type type_ = type::unknown;
  data data_ = {};
  std::string input_;

  static event character(std::string_view input);
  static event character(char c);

  static event special(std::string_view input);
  static event special(std::initializer_list<char> input);

  static event mouse(std::string_view input, struct mouse mouse);

  static const event kb_escape;
  static const event kb_return;  
  static const event kb_backspace;
  static const event kb_delete;
  static const event kb_tab;
  
  bool operator==(const event& other) const { return input_ == other.input_; }
  bool operator!=(const event& other) const { return !(*this == other); }
};


inline static const event kb_escape    = event::special("\x1B");
inline static const event kb_return    = event::special("\r");
inline static const event kb_backspace = event::special({127});
inline static const event kb_delete    = event::special("\x1B[3~");
inline static const event kb_tab       = event::special("\t");


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_EVENT_H