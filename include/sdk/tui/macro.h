#ifndef SDK_TUI_MACRO_H
#define SDK_TUI_MACRO_H

#include <cstddef>
#include <cstdint>


namespace sdk::tui
{

  
/// @brief in ms
constexpr uint8_t frame_rate = 16;

constexpr size_t max_input_size = 128;

/// @brief an estimated number
constexpr size_t n_bytes_per_cell = 25;


} // namespace sdk::tui


#endif // #ifndef SDK_TUI_MACRO_H