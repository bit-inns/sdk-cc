#ifndef SDK_MATH_CONTEXT_H
#define SDK_MATH_CONTEXT_H

#include <cstdint>


namespace sdk::math
{
  

enum class rounding_mode
{
  up,
  down,
  ceiling,
  floor,
  half_up,
  half_down,
  half_even,
  unnecessary
};


struct math_context
{
  /// @brief precision
  uint32_t p_;
  /// @brief rouding mode
  rounding_mode rm_;
};


} // namespace sdk::math


#endif // #ifndef SDK_MATH_CONTEXT_H