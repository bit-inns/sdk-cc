#ifndef SDK_MATH_CONTEXT_H
#define SDK_MATH_CONTEXT_H

#include <cstdint>


namespace sdk::math
{
  

enum class rounding_mode
{
  /// away from 0
  up,
  /// toward 0
  down,
  /// toward +inf
  ceiling,
  /// toward -inf
  floor,
  /// nearest; away from 0
  half_up,
  /// nearest; toward 0
  half_down,
  /// ignore: nearest; ties towards the even number, to reduce systematic rounding bias
  half_even, 
  /// default: throws if rounding required 
  unnecessary
};


struct math_context
{
  static constexpr int automatic = 0;
  /// precision, automatic (0) if no requirement
  uint32_t p_ = automatic;
  /// rouding mode
  rounding_mode rm_ = rounding_mode::half_up;
};


} // namespace sdk::math


#endif // #ifndef SDK_MATH_CONTEXT_H