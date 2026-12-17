#include "sdk/tui/dom/text.h"

#include <algorithm>

#include "sdk/tui/renderer.h"


/**
 * @note: Read Before:
 * 
 * the UTF-8 byte length, unicode code point count and terminal display width are different concepts.
 * 
 * example: bytes in UTF-8
 *       bytes, code points, terminal display cell len
 * A     1      1            1
 * cn    2      1            1
 * è     3      1            1
 * emoj  4      1            2
 * è(ac) 3      2            2
 * 
 * The UTF-8 representation:
 * 你         好          W   o   r   l   d
 * E4 BD A0   E5 A5 BD   57  6F  72  6C  64
 * è(precomposed) : C3 A8; è(decomposed) : 65 CC 80;
 * 
 * The wide character: platform dependent, use char32_t
 * wchar_t : 4 bytes on Unix	typically UTF-32 representation 
 */


namespace sdk::tui::dom
{


  namespace impl
  {


  static std::string_view next_character(std::string_view &s) {
    size_t len = 1;
    while (len < s.size() && (s[len] & 0xc0) == 0x80) ++len;
    const auto c = s.substr(0, len);
    s.remove_prefix(len);
    return c;
  }


  /**
   * Calc the offset space
   * @param space 0-indexed, corresponding to the terminal box
   */
  static int text_offset(int space, alignment::type align) {
    if (align == alignment::center) return space / 2;
    if (align == alignment::end) return space;
    return 0;
  }


  } // namespace impl


text::text(std::string &c, style s, layout l)
    : node(), content_(c), is_secret_(false) { 
  layout_ = l;
  style_ = s; 
}

text::text(std::string &c, style s, layout l, bool is_secret)
    : node(), content_(c), is_secret_(is_secret) { 
  layout_ = l;
  style_ = s;
}

node::requirement text::compute_requirement() const {
  requirement_ = {0, 1};
  int width = 0;
  std::string_view s(content_);
  while (!s.empty()) {
    if (impl::next_character(s) == "\n") {
      /// Todo: we haven't count the terminal cell 2 for 1 code point yet
      ++requirement_.height_;
      width = 0;
    } else {
      requirement_.width_ = std::max(requirement_.width_, ++width);
    }
  }
  return requirement_;
}

void text::render() const {
  /// -2 -1  0  1  2  3  4  5  6  7  8
  ///  H  e  l  l  o     W  o  r  l  d
  ///       ┌─────────────────────────┐
  ///       │l  l  o     W  o  r  l  d│
  ///       └─────────────────────────┘
  const sdk::tui::box view = box::calc_intersection(box_, vpt_);
  if (view.is_empty()) return;

  screen &canvas = renderer::instance()->canvas();

  for (int y = view.y_min_; y <= view.y_max_; ++y) {
    for (int x = view.x_min_; x <= view.x_max_; ++x) {
      canvas.at(x, y) = {0, "", style_};
    }
  }

  const int physical_width = box_.x_max_ - box_.x_min_ + 1;
  const int physical_height = box_.y_max_ - box_.y_min_ + 1;
  
  const auto &align = layout_.alignment_;

  /// we do individual line width count, not: 
  /// const int content_width = requirement_.width_;
  const int content_height = requirement_.height_;

  std::string_view s(content_);

  int top_offset = impl::text_offset(physical_height - content_height, align.y_);
  /// int bot_offset = physical_height - content_height - top_offset;
  int y = box_.y_min_ + top_offset;

  while (!s.empty() && y <= view.y_max_) {
    
    const auto end = s.find('\n');
    auto line = s.substr(0, end);

    if (y >= view.y_min_) {

      int columns = 0;
      for (auto rest = line; !rest.empty(); ++columns) impl::next_character(rest);
      int left_offset = impl::text_offset(physical_width - columns, align.x_);
      int x = box_.x_min_ + left_offset;

      while (!line.empty() && x <= view.x_max_) {
        const auto c = impl::next_character(line);
        if (x >= view.x_min_) { canvas.at(x, y).character_ = is_secret_ ? "*" : c; }
        ++x;
      }
    }

    ++y;
    s.remove_prefix(end == std::string_view::npos ? s.size() : end + 1);
  }
}


} // namespace sdk::tui::dom