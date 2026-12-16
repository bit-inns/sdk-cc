#include "sdk/tui/layout.h"

#include <stdexcept>

namespace sdk::tui
{


bool border::has(side s) const noexcept {
  return (sides_ & s) != 0;
}


layout::layout(type t, data da, direction di) : type_(t), direction_(di), data_(da) {}

layout::layout(type t, data da, direction di, border b) : border_(b), type_(t), direction_(di), data_(da) {}


} // namespace sdk::tui