#ifndef SDK_MATH_CONTEXT_H
#define SDK_MATH_CONTEXT_H

#include <cstdint>


namespace sdk::math
{
  

enum class rounding_mode
{
  /// @brief away from 0
  up,
  /// @brief toward 0
  down,
  /// @brief toward +inf
  ceiling,
  /// @brief toward -inf
  floor,
  /// @brief nearest; away from 0
  half_up,
  /// @brief nearest; toward 0
  half_down,
  /// @brief ignore: nearest; ties towards the even number, to reduce systematic rounding bias
  half_even, 
  /// @brief default: throws if rounding required 
  unnecessary
};


struct math_context
{
  /// @brief precision
  /// 0 : no requirement on precision, ignored
  uint32_t p_;
  /// @brief rouding mode
  rounding_mode rm_;

  math_context() : p_(0), rm_(rounding_mode::half_up) {}
};


} // namespace sdk::math


#endif // #ifndef SDK_MATH_CONTEXT_H