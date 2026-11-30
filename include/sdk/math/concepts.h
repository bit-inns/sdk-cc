#ifndef SDK_MATH_CONCEPTS_H
#define SDK_MATH_CONCEPTS_H

#include <concepts> 
#include <type_traits>


namespace sdk::math
{


template <typename T>
concept is_float_or_double = std::same_as<T, float> || std::same_as<T, double>;


} // namespace sdk::math


#endif // #ifndef SDK_MATH_CONCEPTS_H