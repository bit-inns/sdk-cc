#include "sdk/tui/dom/container.h"

#include <algorithm>

#include "sdk/tui/layout.h"
#include "sdk/tui/renderer.h"


namespace sdk::tui::dom
{


  namespace impl
  {


  static void count_border(node::requirement &res, const border &b) {
    if (b.has(border::left)) ++res.width_;
    if (b.has(border::right)) ++res.width_;
    if (b.has(border::top)) ++res.height_;
    if (b.has(border::bottom)) ++res.height_;
  }

  /**
   * Count the space if the layout is flow
   */
  static void count_space(node::requirement &res, const layout &l, int count, bool horizontal) {
    if (l.type_ != layout::type::flow || count < 2) return;
    const int gaps = std::max(0, l.data_.flow_.gap_) * (count - 1);
    if (horizontal) res.width_ += gaps;
    else res.height_ += gaps;
  }


  static int offset(alignment::type align, int space) {
    if (align == alignment::center) return space / 2;
    if (align == alignment::end) return space;
    return 0;
  }


  static constexpr std::string_view border_char[6][6] {
    /// top left, top right, bottom left, bottom right, horizontal, vertical
    {"\u250C",    "\u2510",  "\u2514",    "\u2518",     "\u2500",   "\u2502"}, /// light
    {"\u250F",    "\u2513",  "\u2517",    "\u251B",     "\u254D",   "\u254F"}, /// dashed
    {"\u250F",    "\u2513",  "\u2517",    "\u251B",     "\u2501",   "\u2503"}, /// heavy
    {"\u2554",    "\u2557",  "\u255A",    "\u255D",     "\u2550",   "\u2551"}, /// double_line
    {"\u256D",    "\u256E",  "\u2570",    "\u256F",     "\u2500",   "\u2502"}, /// rounded
    {" ",         " ",       " ",         " ",          " ",        " "},      /// none
  };

  /**
   * Draw the border based on box and vpt of the container.
   */
  static box draw_border(screen &canvas, const box &b, const box &v, const border &bd, const style &st) {
    /// notice for the following case
    /// 
    /// parent                   parent
    /// ┌──────────────────┐     ┌──────────────────┐
    /// │ ┌──────────────┐ │     │ │ child        │ │
    /// │ │ child        │ │ --> │ │ content      │ │
    /// │ │ content      │ │     │ └──────────────┘ │
    /// │ └──────────────┘ │     │                  │
    /// └──────────────────┘     └──────────────────┘
    /// therefore we must pass both logical content box and viewport to decide if to draw the top border

    const bool left = bd.has(border::left), right = bd.has(border::right);
    const bool top = bd.has(border::top), bottom = bd.has(border::bottom);
    
    const auto &chars = border_char[bd.type_];
    const auto view = box::calc_intersection(b, v);
    for (int y = view.y_min_; y <= view.y_max_; ++y) {
      for (int x = view.x_min_; x <= view.x_max_; ++x) {
        cell &c = canvas.at(x, y);
        c = {0, "", st};

        const bool l = left && x == b.x_min_;
        const bool r = right && x == b.x_max_;

        if (top && y == b.y_min_) {
          c.character_ = chars[l ? 0 : r ? 1 : 4];
        } else if (bottom && y == b.y_max_) {
          c.character_ = chars[l ? 2 : r ? 3 : 4];
        } else if (l || r) {
          c.character_ = chars[5];
        }
      }
    }
    /// return the logical content area excluding borders
    return { b.x_min_+left, b.x_max_-right, b.y_min_+top, b.y_max_-bottom };
  }


  /**
   * Resolve the dimension for calculating viewport assignment.
   * 
   * @invariant 0 <= minimum <= maximum
   */
  static int resolve_dimension(int req, int size, float percent, int minimum, int maximum, int available) {
    int res = req;
    if (size != dimension::automatic) {
      res = size;
    } else if (percent != dimension::automatic) {
      res = static_cast<int>(available * std::clamp(percent, 0.0f, 1.0f));
    }
    return std::clamp(res, minimum, maximum);
  }


  static void distribute_flex(
    std::vector<node::requirement> &sizes, const std::vector<node *> &children, int available, bool horizontal
  ) {
    int total = 0;
    for (const auto &size : sizes) {
      total += horizontal ? size.width_ : size.height_;
    }

    int extra = available - total;

    while (extra != 0) {
      const bool grow = extra > 0;
      int count = 0;

      /// Count children eligible for redistribution.
      for (size_t i = 0; i < children.size(); ++i) {
        const auto &dim = children[i]->layout_.dimension_;

        const int size = horizontal ? sizes[i].width_ : sizes[i].height_;
        const int minimum = horizontal ? dim.min_width_ : dim.min_height_;
        const int maximum = horizontal ? dim.max_width_ : dim.max_height_;

        if (grow && size < maximum) ++count;
        if (!grow && size > minimum) ++count;
      }

      if (count == 0) break;

      const int share = std::max(1, std::abs(extra) / count);

      /// redistribute remaining space within constraints
      for (size_t i = 0; i < children.size() && extra != 0; ++i) {
        const auto &dim = children[i]->layout_.dimension_;

        int &size = horizontal ? sizes[i].width_ : sizes[i].height_;
        const int minimum = horizontal ? dim.min_width_ : dim.min_height_;
        const int maximum = horizontal ? dim.max_width_ : dim.max_height_;

        if (grow) {
          const int delta = std::min({share, extra, maximum - size});
          size += delta;
          extra -= delta;
        } else {
          const int delta = std::min({share, -extra, size - minimum});
          size -= delta;
          extra += delta;
        }
      }
    }
  }


  } // namespace impl


hbox::hbox() : node() {
  layout_.type_ = layout::type::flex;
  layout_.direction_ = direction::right;
}

hbox::hbox(layout l) : node() {
  layout_ = l;
}

node::requirement hbox::compute_requirement() const {
  if (requirement_valid_) return requirement_;
  requirement_ = {};
  for (node *child : children_) {
    const auto r = child->compute_requirement();
    requirement_.width_ += r.width_;
    requirement_.height_ = std::max(requirement_.height_, r.height_);
  }
  impl::count_border(requirement_, layout_.border_);
  impl::count_space(requirement_, layout_, static_cast<int>(children_.size()), true);
  requirement_valid_ = true;
  return requirement_;
}

void hbox::render() const {
  const auto view = box::calc_intersection(box_, vpt_);
  if (view.is_empty()) return;  

  /// draw the box
  screen &canvas = renderer::instance()->canvas();
  const auto space = impl::draw_border(canvas, box_, vpt_, layout_.border_, style_);

  /// main : calc logic content space and canvas viewport space

  if (children_.empty()) return;
  const auto viewport = box::calc_intersection(space, vpt_);
  if (viewport.is_empty()) {
    for (node *child : children_) child->vpt_ = viewport;
    return;
  }

  const int space_width = space.x_max_ - space.x_min_ + 1;
  const int space_height = space.y_max_ - space.y_min_ + 1;

  const int nchildren = static_cast<int>(children_.size());

  const bool flex = layout_.type_ == layout::type::flex;
  const bool flow = layout_.type_ == layout::type::flow;
  const bool scrollable = layout_.overflow_.type_ == overflow::scrollable;

  const int gap = flow ? std::max(0, layout_.data_.flow_.gap_) : 0;
  const int gaps = gap * (nchildren - 1);
  const int available = std::max(0, space_width-gaps);

  const bool reverse_direction = layout_.direction_ == direction::left;
  
  std::vector<requirement> sizes(nchildren);
  int total_width = 0;
  for (int i = 0; i < nchildren; ++i) { 
    const node *child = children_[i];
    const auto &r = child->requirement_;
    const auto &d = child->layout_.dimension_;
    sizes[i].width_ = impl::resolve_dimension(r.width_, d.width_, d.width_p_, d.min_width_, d.max_width_, available);
    sizes[i].height_ = impl::resolve_dimension(
      r.height_, d.height_, d.height_p_, d.min_height_, d.max_height_, space_height
    );
    total_width += sizes[i].width_;
  }
  if (flex && (!scrollable || total_width < available)) {
    impl::distribute_flex(sizes, children_, available, true);
    total_width = 0;
    for (const auto &size : sizes) total_width += size.width_;
  }

  total_width += gaps;
  const auto &align = layout_.alignment_;
  const int left_offset = impl::offset(align.x_, space_width-total_width);
  const int start = space.x_min_ + left_offset;
  int x = reverse_direction ? start + total_width : start;
  
  /// assign the calculated result and render
  for (int i = 0; i < nchildren; ++i) {
    node *child = children_[i];

    const int width = sizes[i].width_;
    const int height = sizes[i].height_;

    const int top_offset = impl::offset(align.y_, space_height-height);
    const int left = reverse_direction ? x - width : x;
    const int top = space.y_min_ + top_offset;

    const sdk::tui::box allocated = { left, left + width - 1, top, top + height - 1 };
    child->vpt_ = box::calc_intersection(allocated, viewport);

    const auto &r = child->requirement_;
    const auto &child_align = child->layout_.alignment_;
    const int logical_width = std::max(width, r.width_);
    const int logical_height = std::max(height, r.height_);
    const int logical_left = left + impl::offset(child_align.x_, width - logical_width);
    const int logical_top = top + impl::offset(child_align.y_, height - logical_height);
    child->box_ = {
      logical_left, logical_left + logical_width - 1,
      logical_top, logical_top + logical_height - 1
    };
    
    if (!child->vpt_.is_empty()) child->render();
    x += reverse_direction ? -(width + gap) : width + gap;
  }
}


vbox::vbox() : node() {
  layout_.type_ = layout::type::flex;
  layout_.direction_ = direction::down;
}

vbox::vbox(layout l) : node() { layout_ = l; }

node::requirement vbox::compute_requirement() const {
  if (requirement_valid_) return requirement_;
  requirement_ = {};
  for (node *child : children_) {
    const auto r = child->compute_requirement();
    requirement_.width_ = std::max(requirement_.width_, r.width_);
    requirement_.height_ += r.height_;
  }
  impl::count_border(requirement_, layout_.border_);
  impl::count_space(requirement_, layout_, static_cast<int>(children_.size()), false);
  requirement_valid_ = true;
  return requirement_;
}

void vbox::render() const {
  const auto view = box::calc_intersection(box_, vpt_);
  if (view.is_empty()) return;

  /// draw the box
  screen &canvas = renderer::instance()->canvas();
  const auto space = impl::draw_border(canvas, box_, vpt_, layout_.border_, style_);

  /// main : calc logic content space and canvas viewport space

  if (children_.empty()) return;
  const auto viewport = box::calc_intersection(space, vpt_);
  if (viewport.is_empty()) {
    for (node *child : children_) child->vpt_ = viewport;
    return;
  }

  const int space_width = space.x_max_ - space.x_min_ + 1;
  const int space_height = space.y_max_ - space.y_min_ + 1;

  const int nchildren = static_cast<int>(children_.size());

  const bool flex = layout_.type_ == layout::type::flex;
  const bool flow = layout_.type_ == layout::type::flow;
  const bool scrollable = layout_.overflow_.type_ == overflow::scrollable;

  const int gap = flow ? std::max(0, layout_.data_.flow_.gap_) : 0;
  const int gaps = gap * (nchildren - 1);
  const int available = std::max(0, space_height-gaps);

  const bool reverse_direction = layout_.direction_ == direction::up;

  std::vector<requirement> sizes(nchildren);
  int total_height = 0;
  for (int i = 0; i < nchildren; ++i) {
    const node *child = children_[i];
    const auto &r = child->requirement_;
    const auto &d = child->layout_.dimension_;
    sizes[i].width_ = impl::resolve_dimension(r.width_, d.width_, d.width_p_, d.min_width_, d.max_width_, space_width);
    sizes[i].height_ = impl::resolve_dimension(
      r.height_, d.height_, d.height_p_, d.min_height_, d.max_height_, available
    );
    total_height += sizes[i].height_;
  }
  if (flex && (!scrollable || total_height < available)) {
    impl::distribute_flex(sizes, children_, available, false);
    total_height = 0;
    for (const auto &size : sizes) total_height += size.height_;
  }

  total_height += gaps;
  const auto &align = layout_.alignment_;
  const int top_offset = impl::offset(align.y_, space_height-total_height);
  const int start = space.y_min_ + top_offset;
  int y = reverse_direction ? start + total_height : start;

  /// assign the calculated result and render
  for (int i = 0; i < nchildren; ++i) {
    node *child = children_[i];

    const int width = sizes[i].width_;
    const int height = sizes[i].height_;

    const int left_offset = impl::offset(align.x_, space_width-width);
    const int left = space.x_min_ + left_offset;
    const int top = reverse_direction ? y - height : y;

    const sdk::tui::box allocated = { left, left + width - 1, top, top + height - 1 };
    child->vpt_ = box::calc_intersection(allocated, viewport);

    const auto &r = child->requirement_;
    const auto &child_align = child->layout_.alignment_;
    const int logical_width = std::max(width, r.width_);
    const int logical_height = std::max(height, r.height_);
    const int logical_left = left + impl::offset(child_align.x_, width - logical_width);
    const int logical_top = top + impl::offset(child_align.y_, height - logical_height);
    child->box_ = {
      logical_left, logical_left + logical_width - 1,
      logical_top, logical_top + logical_height - 1
    };

    if (!child->vpt_.is_empty()) child->render();
    y += reverse_direction ? -(height + gap) : height + gap;
  }
}


  namespace impl
  {


  static layout::grid grid_shape(layout::grid grid, int count) {
    grid.dimx_ = std::max(1, grid.dimx_);
    grid.dimy_ = std::max(1, grid.dimy_);
    if (count > 0) grid.dimy_ = std::max(grid.dimy_, 1 + (count - 1) / grid.dimx_);
    return grid;
  }

  /// Give leftover cells to the first columns or rows.
  static int grid_offset(int index, int length, int count) {
    return index * (length / count) + std::min(index, length % count);
  }


  } // namespace impl


gridbox::gridbox() : node() {
  layout_.type_ = layout::type::grid;
  layout_.direction_ = direction::right;
  layout_.data_.grid_ = {1, 1};
}

node::requirement gridbox::compute_requirement() const {
  if (requirement_valid_) return requirement_;
  requirement_ = {};
  const auto grid = impl::grid_shape(layout_.data_.grid_, static_cast<int>(children_.size()));

  /// Each cell must accommodate the widest and tallest child.
  for (node *child : children_) {
    const auto r = child->compute_requirement();
    requirement_.width_ = std::max(requirement_.width_, r.width_);
    requirement_.height_ = std::max(requirement_.height_, r.height_);
  }
  requirement_.width_ *= grid.dimx_;
  requirement_.height_ *= grid.dimy_;
  impl::count_border(requirement_, layout_.border_);
  requirement_valid_ = true;
  return requirement_;
}

void gridbox::render() const {
  const auto view = box::calc_intersection(box_, vpt_);
  if (view.is_empty()) return;

  screen &canvas = renderer::instance()->canvas();
  const auto space = impl::draw_border(canvas, box_, vpt_, layout_.border_, style_);

  if (children_.empty()) return;
  const auto viewport = box::calc_intersection(space, vpt_);
  if (viewport.is_empty()) {
    for (node *child : children_) child->vpt_ = viewport;
    return;
  }

  const int space_width = space.x_max_ - space.x_min_ + 1;
  const int space_height = space.y_max_ - space.y_min_ + 1;
  const int nchildren = static_cast<int>(children_.size());
  const auto grid = impl::grid_shape(layout_.data_.grid_, nchildren);
  const auto &align = layout_.alignment_;

  for (int i = 0; i < nchildren; ++i) {
    node *child = children_[i];
    const int row = i / grid.dimx_;
    const int column = i % grid.dimx_;

    /// Divide the logical space before applying ancestor clipping.
    const int x = impl::grid_offset(column, space_width, grid.dimx_);
    const int y = impl::grid_offset(row, space_height, grid.dimy_);
    const int cell_width = impl::grid_offset(column + 1, space_width, grid.dimx_) - x;
    const int cell_height = impl::grid_offset(row + 1, space_height, grid.dimy_) - y;
    const sdk::tui::box slot = {
      space.x_min_ + x, space.x_min_ + x + cell_width - 1,
      space.y_min_ + y, space.y_min_ + y + cell_height - 1
    };

    /// Automatic dimensions fill the slot. Percentages are relative to it.
    const auto &d = child->layout_.dimension_;
    const int width = impl::resolve_dimension(
      cell_width, d.width_, d.width_p_, d.min_width_, d.max_width_, cell_width
    );
    const int height = impl::resolve_dimension(
      cell_height, d.height_, d.height_p_, d.min_height_, d.max_height_, cell_height
    );
    const int left = slot.x_min_ + impl::offset(align.x_, cell_width - width);
    const int top = slot.y_min_ + impl::offset(align.y_, cell_height - height);

    const sdk::tui::box allocated = { left, left + width - 1, top, top + height - 1 };
    child->vpt_ = box::calc_intersection(allocated, box::calc_intersection(slot, viewport));

    const auto &r = child->requirement_;
    const auto &child_align = child->layout_.alignment_;
    const int logical_width = std::max(width, r.width_);
    const int logical_height = std::max(height, r.height_);
    const int logical_left = left + impl::offset(child_align.x_, width - logical_width);
    const int logical_top = top + impl::offset(child_align.y_, height - logical_height);
    child->box_ = {
      logical_left, logical_left + logical_width - 1,
      logical_top, logical_top + logical_height - 1
    };

    if (!child->vpt_.is_empty()) child->render();
  }
}


} // namespace sdk::tui::dom