#ifndef SDK_TUI_COMPONENTS_INPUT_H
#define SDK_TUI_COMPONENTS_INPUT_H

#include <functional>
#include <string>

#include "sdk/tui/component.h"
#include "sdk/tui/dom/node.h"


namespace sdk::tui
{


class input : public component 
{
public:

  struct input_style
  {
    bool is_secret_ : 1 = false;
    bool multiline_ : 1 = false;
  };

private:

  input_style input_style_;

  const std::string placeholder_;
  std::string content_;
  std::string storage_;

public:

  input();
  input(std::string_view placeholder);
  input(std::string_view placeholder, input_style inst);

private:

  void bind_default_events();
};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_COMPONENTS_INPUT_H