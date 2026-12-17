#include "sdk/tui/renderer.h"

#include <algorithm>
#include <iostream>
#include <utility>

#include "sdk/tui/terminal.h"


namespace sdk::tui
{


  namespace impl
  {


  /**
   * Move the cursor to a specific position
   * @param f true if absolute, false if relative
   */
  static void move_cursor(std::string &out, bool f, int r, int c) {
    if (f) {
      out += "\033[";
      out += std::to_string(r+1);
      out += ';';
      out += std::to_string(c+1);
      out += 'H';
    } else {
      if (r != 0) {
        out += "\033[";
        out += std::to_string(std::abs(r));
        out += r > 0 ? 'B' : 'A';
      }
      if (c != 0) {
        out += "\033[";
        out += std::to_string(std::abs(c));
        out += c > 0 ? 'C' : 'D';
      }
    }
  }


  static void set_font(std::string &out, const font &f) {
    out += "\033[22;24";
    if (f.bold_) out += ";1";
    if (f.dim_)  out += ";2";
    out += f.blink_         ? ";5" : ";25";
    out += f.italic_        ? ";3" : ";23";
    out += f.inverted_      ? ";7" : ";27";
    out += f.strikethrough_ ? ";9" : ";29";
    if (f.underlined_double_) {
      out += ";21";
    } else if (f.underlined_) {
      out += ";4";
    }
    out += 'm';
  }

  static void set_color(std::string &out, bool f, const utils::color &c)
  {
    out.append("\033[");
    switch (c.type_) {
      case utils::color::color_type::palette1:
        out.append(f ? "39" : "49");
        break;
      case utils::color::color_type::palette16: {
        const int index = c.red_;
        const int code = index < 8 ? 30 + index : 90 + (index - 8);
        out.append(std::to_string(code + (f ? 0 : 10)));
        break;
      }
      case utils::color::color_type::palette256:
        out.append(f ? "38;5;" : "48;5;");
        out.append(std::to_string(c.red_));
        break;
      case utils::color::color_type::true_color:
        out.append(f ? "38;2;" :  "48;2;");
        out.append(std::to_string(c.red_));
        out.push_back(';');
        out.append(std::to_string(c.green_));
        out.push_back(';');
        out.append(std::to_string(c.blue_));
        break;
    }
    out.push_back('m');
  }


  } // namespace impl


renderer::renderer() : old_(), buf_(), updated_(true) {}

renderer *renderer::instance() {
  static renderer *r = new renderer();
  return r;
}

void renderer::render(dom::node *root) {
  if (!updated_ || !root || !buf_.dimx_ || !buf_.dimy_) return;
  updated_ = false;

  /// calculate the layout and let nodes compute changes in the buf screen
  root->compute_requirement();

  root->box_.x_min_ = 0;
  root->box_.x_max_ = buf_.dimx_ - 1;
  root->box_.y_min_ = 0;
  root->box_.y_max_ = buf_.dimy_ - 1;

  root->vpt_.x_min_ = 0;
  root->vpt_.x_max_ = buf_.dimx_ - 1;
  root->vpt_.y_min_ = 0;
  root->vpt_.y_max_ = buf_.dimy_ - 1;
  
  root->render();

  /// main
  std::string res;
  if (buf_.dimx_ != old_.dimx_ || buf_.dimy_ != old_.dimy_) { /// repaint entire buf
    hide_cursor(res);
    style prev = buf_.at(0, 0).style_;
    set_style(res, prev);

    for (int y = 0; y < buf_.dimy_; ++y) {
      impl::move_cursor(res, true, y, 0);
      for (int x = 0; x < buf_.dimx_; ++x) {
        const cell &c = buf_.at(x, y);
        if (prev != c.style_) {
          prev = c.style_;
          set_style(res, prev);
        }
        res += c.character_.empty() ? " " : c.character_;
      }
    }
    old_ = buf_;
  } else { /// differential rendering
    for (int x = 0; x < buf_.dimx_; ++x) {
      for (int y = 0; y < buf_.dimy_; ++y) {
        const cell &c = buf_.at(x, y);
        if (c != old_.at(x, y)) {
          if (res.empty()) hide_cursor(res);
          impl::move_cursor(res, true, y, x);
          set_style(res, c.style_);
          res += c.character_.empty() ? " " : c.character_;
          old_.at(x, y) = c;
        }
      }
    }
    old_.cursor_ = buf_.cursor_;
  }
  if (res.empty()) return;
  show_cursor(res);
  std::cout << res << std::flush;
}

void renderer::resize(int dimx, int dimy) {
  if (dimx <= 0 || dimy <= 0) return;
  if (dimx == buf_.dimx_ && dimy == buf_.dimy_) return;
  buf_.state_.resize(dimx);
  for (auto &column : buf_.state_) column.resize(dimy);
  buf_.dimx_ = dimx;
  buf_.dimy_ = dimy;
  invalidate();
}

screen &renderer::canvas() { return buf_; }

void renderer::invalidate() { updated_ = true; }

void renderer::clear() const { std::cout << "\033[2J\033[H" << std::flush; }

void renderer::hide_cursor() const { std::cout << "\033[?25l" << std::flush; }
void renderer::hide_cursor(std::string &out) const { out += "\033[?25l"; }

void renderer::show_cursor() const { std::cout << "\033[?25h" << std::flush; }
void renderer::show_cursor(std::string &out) const { out += "\033[?25h"; }

void renderer::set_style(std::string &out, const style &s) const { 
  impl::set_font(out, s.font_);
  impl::set_color(out, true, s.color_.foreground_);
  impl::set_color(out, false, s.color_.background_);
}

void renderer::clear_style(std::string &out, const style &s) const { out += "\033[0m"; }

  
} // namespace sdk::tui
