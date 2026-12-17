#ifndef SDK_TUI_DOM_TEXT_H
#define SDK_TUI_DOM_TEXT_H

#include <string>
#include <string_view>

#include "sdk/tui/dom/node.h"


namespace sdk::tui::dom
{


class text : public node
{
private:

  std::string &content_;
  bool is_secret_;

public:

  text(std::string &c, style s, layout l);
  text(std::string &c, style s, layout l, bool is_secret);

  requirement compute_requirement() const override;

  /**
   * Render the content into the canvas, currently considers:
   * 1. layout: alignment, overflow
   * 2. style: font, color
   * the direction will not be considered, as we do not provide string rendering other then from left to right.
   * 
   * Specifically, if the content cannot fit in the `box`, then we clip the string based on alignment, the calculated view
   * will be passed in `vpt` by the parent container.
   */
  void render() const override;

  void set_secret(bool f) { is_secret_ = f; }
};


} // namespace sdk::tui::dom


#endif // #ifndef SDK_TUI_DOM_TEXT_H