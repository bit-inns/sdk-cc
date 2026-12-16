#include "sdk/tui/canvas.h"

#include <cmath>


namespace sdk::tui
{


bool cell::operator==(const cell &other) const {
  return character_ == other.character_ &&
         hyperlink_ == other.hyperlink_ &&
         style_ == other.style_;
}


box box::calc_intersection(box a, box b) {
  return box{
    std::max(a.x_min_, b.x_min_),
    std::min(a.x_max_, b.x_max_),
    std::max(a.y_min_, b.y_min_),
    std::min(a.y_max_, b.y_max_),
  };
}

box box::calc_union(box a, box b) {
  return box{
    std::min(a.x_min_, b.x_min_),
    std::max(a.x_max_, b.x_max_),
    std::min(a.y_min_, b.y_min_),
    std::max(a.y_max_, b.y_max_),
  };
}

void box::shift(int x, int y) {
  x_min_ += x;
  x_max_ += x;
  y_min_ += y;
  y_max_ += y;
}

bool box::contain(int x, int y) const { return x_min_ <= x && x_max_ >= x && y_min_ <= y && y_max_ >= y; }

bool box::is_empty() const { return x_min_ > x_max_ || y_min_ > y_max_; }


screen::screen() : dimx_(0), dimy_(0), cursor_{}, state_{} {}

screen::~screen() {}

cell &screen::at(int x, int y) { return state_[x][y]; }

const cell &screen::at(int x, int y) const { return state_[x][y]; }


} // namespace sdk::tui