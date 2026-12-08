#ifndef SDK_TUI_COMPONENTS_INPUT_H
#define SDK_TUI_COMPONENTS_INPUT_H

#include <functional>
#include <string>

#include "sdk/tui/component.h"
#include "sdk/tui/node.h"


namespace sdk::tui
{


class input : public component 
{
private:

  struct input_style
  {
    bool secret_    : 1 = false;
    bool multiline_ : 1 = false;
  };

private:

  input_style input_style_;

  const std::string placeholder_;
  std::string content_;

public:

  input();
  input(std::string_view placeholder);
  
  void set_height(int h);
  void set_height(float p);

  void set_secret(bool f);
};


// struct input_option 
// {
//   std::string content_ = "";
//   std::string placeholder_ = "";

//   std::function<node(input_state)> transform_;

//   std::function<void()> on_change = [] {};
//   std::function<void()> on_enter = [] {};
// };

  
struct input_style
{

};


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_COMPONENTS_INPUT_H