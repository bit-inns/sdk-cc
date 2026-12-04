#include "sdk/tui/canvas.h"

#include <cmath>


namespace sdk::tui
{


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


screen::screen() {

}

screen::~screen() {

}

std::string screen::calc_string() {
  std::string res;
  res.reserve(dimx_*dimy_*n_bytes_per_cell);

  for (int y = 0; y < dimy_; ++y) {

  }
}

std::string screen::calc_string(const screen &old) {
  if (old.dimx_ != dimx_ || old.dimy_ != dimy_ || dimx_ == 0 || dimy_ == 0) { return calc_string(); }

  
}


  namespace details
  {


  void set_color(std::string &s, const color &c, bool f) {
    s.append("\033[");
    switch (c.type_) {
      case color::color_type::palette1:
        s.append(f ? "39" : "49");
        break;
      case color::color_type::palette16: {
        const int index = c.red_;
        const int code = index < 8 ? 30 + index : 90 + (index - 8);
        s.append(std::to_string(code + (f ? 0 : 10)));
        break;
      }
      case color::color_type::palette256:
        s.append(f ? "38;5;" : "48;5;");
        s.append(std::to_string(c.red_));
        break;
      case color::color_type::true_color:
        s.append(f ? "38;2;" : "48;2;");
        s.append(std::to_string(c.red_));
        s.push_back(';');
        s.append(std::to_string(c.green_));
        s.push_back(';');
        s.append(std::to_string(c.blue_));
        break;
    }
    s.push_back('m');
  }

    
  } // namespace details


void move_by(std::string &s, int r, int c) {
  if (r != 0) {
    s += "\033[";
    s += std::to_string(std::abs(r));
    s += r > 0 ? 'B' : 'A';
  }
  if (c != 0) {
    s += "\033[";
    s += std::to_string(std::abs(c));
    s += c > 0 ? 'C' : 'D';
  }
}


} // namespace sdk::tui