#ifndef SDK_TUI_RENDERER_H
#define SDK_TUI_RENDERER_H

#include <string>
#include <unordered_map>

#include "sdk/tui/canvas.h"
#include "sdk/tui/dom/node.h"


namespace sdk::tui
{


class renderer
{
public:

  static renderer *instance();

private:

  screen old_;
  screen buf_;
  bool updated_;

public:

  /**
   * Render using differential rendering, by comparing the different cells between new and old screen state, use 
   * instruction set to update the terminal.
   */
  void render(dom::node *root);

  void resize(int dimx, int dimy);

  /**
   * This is called by nodes to modify the screen's state_.
   */
  screen &canvas();

  /**
   * This is called by component and other external sources during event dispatching etc.
   */
  void invalidate();

private:

  renderer();
  renderer(const renderer &) = delete;
  
  renderer &operator=(const renderer &) = delete;

private: /// private helpers

  void clear() const;

  /**
   * Hide the cursor during rendering.
   */
  void hide_cursor() const;
  void hide_cursor(std::string &out) const;

  void show_cursor() const;
  void show_cursor(std::string &out) const;
  
  /**
   * Set style for the next contents by generating instructions like "\033[1;38;2;255;100;50;48;5;230m".
   */
  void set_style(std::string &out, const style &s) const;

  /**
   * Normally not needed, reserved in case.
   */
  void clear_style(std::string &out, const style &s) const;
};

  
} // namespace sdk::tui


#endif // #ifndef SDK_TUI_RENDERER_H