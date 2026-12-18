#ifndef SDK_MATH_BIG_NUM_H
#define SDK_MATH_BIG_NUM_H

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "sdk/math/concepts.h"
#include "sdk/math/context.h"


namespace sdk::math
{
  

/** 
 * @note: Read Before:
 * 
 * The big integer is implemented like this:
 * 1. int to represent sign: -1 negative, 0 zero, +1 positive
 * 2. the magnitude (most significant digit first): if it is {1, 2, 3}, then the number stored is
 *    1*(2^32)^2 + 2*(2^32)^1 + 3*1
 */


class big_integer
{
private:

  friend class big_decimal;

  int sign_;
  /// most significant first
  std::vector<uint32_t> mag_;

public:
  
  big_integer();
  explicit big_integer(int64_t value);
  explicit big_integer(std::string_view value, unsigned radix = 10);
  big_integer(const big_integer &) = default;
  big_integer(big_integer &&other) noexcept;

  ~big_integer() = default;
  
  big_integer &operator=(const big_integer &) = default;  
  big_integer &operator=(big_integer &&other) noexcept;

  bool operator==(const big_integer &other) const;

  std::strong_ordering operator<=>(const big_integer &other) const;

  std::string to_string(unsigned radix = 10) const;
  
  int signum() const;

  big_integer abs() const;

  big_integer negate() const;

  int compare_to(const big_integer &other) const;

  big_integer add(const big_integer &other) const;

  big_integer subtract(const big_integer &other) const;
  
  big_integer multiply(const big_integer &other) const;

  big_integer divide(const big_integer &other) const;

  big_integer remainder(const big_integer &other) const;

  big_integer mod(const big_integer &n) const;

  big_integer pow(int64_t n) const;

  big_integer gcd(const big_integer &other) const;
  
private:

  static constexpr char digits_[] = "0123456789abcdefghijklmnopqrstuvwxyz";

private:

  static unsigned digit(char ch);

  void normalize();

  std::pair<big_integer, big_integer> divide_and_remainder(const big_integer &other) const;

  int mag_cmp(const big_integer &other) const;

  void mag_sub(const big_integer &other);

  uint32_t mag_div(uint32_t divisor);

  void mag_push(uint32_t f, uint32_t n);

  uint32_t mag_at(size_t i) const;
};


/** 
 * @note: Read Before:
 * 
 * The decimal stored like: (bits) 
 *    float:  s(1)-S exponent( 8)-E frac(23)-F
 *    double: s(1)-S exponent(11)-E frac(52)-F
 * val = (-1)^S * (1.F)_2 * 2^(E-B)
 * 
 * here, 1.F is in binary, so it looks like 1.0010101... , 
 * B is 2^(8-1) for float, 2^(11-1) for double
 * 
 * To convert it to our implmentation, where we use big int and scale, we need
 */


class big_decimal
{
private:
  
  big_integer n_;
  int32_t scale_;
  /// note!!: The scale_ is in radix 10, but n_ can have its own radix for string conversion.

public:

  big_decimal() : scale_(0), n_{} {}
  template<typename T>
  requires is_float_or_double<T>
  explicit big_decimal(T v) : scale_(0) {
    if (!std::isfinite(v)) throw std::invalid_argument("invalid decimal constructed");
    constexpr int bits = std::numeric_limits<T>::digits; /// double 52, float 24
    int e = 0;
    const T f = std::frexp(v, &e);
    int64_t significand = static_cast<int64_t>(std::ldexp(f, bits));
    e -= bits;
    while (e < 0 && significand % 2 == 0) {
      significand /= 2;
      ++e;
    }
    n_ = big_integer(significand);
    if (e < 0) { /// v = n_ / 2^e
      scale_ = -e;
      const big_integer five(5);
      for (int i = 0; i < scale_; ++i) n_ = n_.multiply(five);
    } else {
      /// scale_ = 0
      const big_integer two(2);
      for (int i = 0; i < e; ++i) n_ = n_.multiply(two);
    }
  }
  template<typename T, std::enable_if_t<std::is_same_v<T, long double>, int> = 0>
  explicit big_decimal(T) = delete;
  explicit big_decimal(std::string_view value);

  ~big_decimal() = default;

  inline int signum() const { return n_.signum(); }

  std::size_t precision() const { return n_.abs().to_string().size(); }

  int32_t scale() const { return scale_; }

  big_integer unscaled_value() const { return n_; }

  big_decimal set_scale(int32_t scale, rounding_mode mode = rounding_mode::unnecessary) const;

  big_decimal abs() const { return big_decimal(n_.abs(), scale_); }

  big_decimal negate() const { return big_decimal(n_.negate(), scale_); }

  int compare_to(const big_decimal &other) const;

  big_decimal strip_trailing_zeros() const;

  big_decimal round(math_context ctx) const;

  big_decimal add(const big_decimal &other) const;
  big_decimal add(const big_decimal &other, math_context ctx) const { return add(other).round(ctx); }

  big_decimal subtract(const big_decimal &other) const { return add(other.negate()); }
  big_decimal subtract(const big_decimal &other, math_context ctx) const { return add(other.negate(), ctx); }

  big_decimal multiply(const big_decimal &other) const;
  big_decimal multiply(const big_decimal &other, math_context ctx) const { return multiply(other).round(ctx); }

  /**
   * Exact divide, throw non terminating exception if 1 / 3
   */
  big_decimal divide(const big_decimal &other) const;
  /**
   * Inherit the dividend's scale, to perform divide with rounding mode
   */
  big_decimal divide(const big_decimal &other, rounding_mode mode) const;
  big_decimal divide(const big_decimal &other, int32_t scale, rounding_mode mode) const;
  big_decimal divide(const big_decimal &other, math_context ctx) const;

  big_integer to_big_integer() const { return set_scale(0, rounding_mode::down).unscaled_value(); }
  big_integer to_big_integer_exact() const { return set_scale(0).unscaled_value(); }

  std::string to_string(unsigned radix = 10) const;

private:

  static constexpr int32_t min_scale = std::numeric_limits<int32_t>::min();
  static constexpr int32_t max_scale = std::numeric_limits<int32_t>::max();

  static int64_t parse_exponent(std::string_view value);

  static big_integer round_quotient(big_integer q, int sign, int half, rounding_mode mode);

  static int32_t scale_normed(int32_t s, bool f);

  static int compare_digits(std::string_view left, std::string_view right);

private:

  explicit big_decimal(int64_t value) : n_(value), scale_(0) {}
  explicit big_decimal(big_integer n, int32_t s = 0) : n_(std::move(n)), scale_(s) {}

  big_integer n_scaled(int32_t scale) const;

  void strip_zeros_to(int32_t target);

  std::pair<big_decimal, bool> divide_impl(const big_decimal &other, int32_t scale, rounding_mode mode) const;
};


} // namespace sdk::math


#endif // #ifndef SDK_MATH_BIG_NUM_H