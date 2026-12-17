#ifndef SDK_TUI_DOM_NODE_H
#define SDK_TUI_DOM_NODE_H

#include <vector>

#include "sdk/tui/canvas.h"
#include "sdk/tui/layout.h"
#include "sdk/tui/style.h"


namespace sdk::tui::dom
{


class node
{
public:

  struct requirement
  {
    int width_  = 0;
    int height_ = 0;
  };

private:

  static inline int id_counter_ = 0;
  int id_;

public:

  /// @brief logical pos, abs on canvas, only overlapped portion with vpt will be rendered
  box box_;
  /// @brief visible pos, node draw on this
  box vpt_;

  layout layout_;
  style style_;

  std::vector<node *> children_;

  mutable requirement requirement_;
  mutable bool requirement_valid_ = false;

public:

  virtual ~node() = default;

  /**
   * For children to report their content layout requirements.
   */
  virtual requirement compute_requirement() const = 0;

  /**
   * For each node to use box model to modify the renderer's buffer canvas.
   */
  virtual void render() const = 0;

protected:
  
  node() : id_(id_counter_++) {}
  node(const node &) = delete;
  
  node &operator=(const node &) = delete;
};

  
} // namespace sdk::tui::dom


#endif // #ifndef SDK_TUI_DOM_NODE_H