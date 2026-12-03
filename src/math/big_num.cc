#include "sdk/math/big_num.h"


namespace sdk::math
{



explicit big_decimal::big_decimal(std::string_view value) : scale_(0) {
  std::size_t pos = 0;
  std::string digits;
  if (!value.empty() && (value.front() == '+' || value.front() == '-')) {
    if (value.front() == '-') digits.push_back('-');
    ++pos;
  }

  int64_t fraction = 0;
  bool point = false;
  bool has_digits = false;
  for (; pos < value.size() && value[pos] != 'e' && value[pos] != 'E'; ++pos) {
    const char ch = value[pos];
    if (ch == '.' && !point) {
      point = true;
    } else {
      if (ch < '0' || ch > '9') throw std::invalid_argument("invalid decimal digit");
      has_digits = true;
      digits.push_back(ch);
      if (point) ++fraction;
    }
  }
  if (!has_digits) throw std::invalid_argument("missing decimal digits");
  const int64_t exponent = pos == value.size() ? 0 : parse_exponent(value.substr(pos+1));
  const int64_t scale = fraction - exponent;
  if (scale < min_scale || scale > max_scale) throw std::invalid_argument("decimal scale out of range");
  scale_ = static_cast<int32_t>(scale);
  n_ = big_integer(digits);
}


big_decimal big_decimal::set_scale(int32_t scale, rounding_mode mode = rounding_mode::unnecessary) const {
  if (scale >= scale_ || !signum()) return big_decimal(n_scaled(scale), scale);

  const int64_t drop = int64_t{scale_} - scale;
  if (drop > static_cast<int64_t>(precision())) {
    return big_decimal(round_quotient({}, signum(), -1, mode), scale);
  }
  const big_integer divisor = big_integer(10).pow(drop);
  auto [q, r] = n_.divide_and_remainder(divisor);
  if (r.signum()) {
    q = round_quotient( std::move(q), signum(), r.abs().multiply(big_integer(2)).compare_to(divisor.abs()), mode );
  }
  return big_decimal(std::move(q), scale);
}


int big_decimal::compare_to(const big_decimal &other) const {
  if (scale_ == other.scale_) return n_.compare_to(other.n_);

  int sign = signum();
  if (sign != other.signum()) return sign < other.signum() ? -1 : 1;
  if (!sign) return 0;

  if (scale_ > other.scale_) return -other.compare_to(*this);

  /// cmp 12.34 and 12.345, make 12.345 -> 12.34 and has_remainder
  big_integer n = other.n_;
  int64_t drop = int64_t{other.scale_} - scale_;
  bool has_remainder = false;
  /// max of uint32_t -> div by 1e9
  while (drop >= 9 && n.signum()) {
    if (n.mag_div(1'000'000'000)) has_remainder = true;
    drop -= 9;
  }
  if (drop && n.signum()) {
    uint32_t divisor = 1;
    for (int64_t i = 0; i < drop; ++i) divisor *= 10;
    if (n.mag_div(divisor)) has_remainder = true;
  }

  const int cmp = n_.mag_cmp(n);
  return sign * (cmp == 0 && has_remainder ? -1 : cmp);
}


big_decimal big_decimal::strip_trailing_zeros() const {
  if (!signum()) return {};
  big_decimal res = *this;
  res.strip_zeros_to(min_scale);
  if (res.scale_ == min_scale && res.n_.remainder(big_integer(10)).signum() == 0) {
    throw std::overflow_error("decimal scale out of range");
  }
  return res;
}


big_decimal big_decimal::round(math_context ctx) const {
  if (!ctx.p_) return *this;
  
  big_decimal res = *this;
  int64_t drop = static_cast<int64_t>(res.precision()) - ctx.p_;
  while (drop > 0) {
    const int32_t s = scale_normed(int64_t{res.scale_}-drop, false);
    res = res.set_scale(s, ctx.rm_);
    drop = static_cast<int64_t>(res.precision()) - ctx.p_;
  }
  return res;
}


big_decimal big_decimal::add(const big_decimal &other) const {
  const int32_t s = std::max(scale_, other.scale_);
  return big_decimal(n_scaled(s).add(other.n_scaled(s)), s);
}


big_decimal big_decimal::multiply(const big_decimal &other) const {
  const int64_t s = int64_t{scale_} + other.scale_;
  return big_decimal(n_.multiply(other.n_), scale_normed(s, signum() == 0));
}


big_decimal big_decimal::divide(const big_decimal &other) const {
  if (!other.signum()) throw std::domain_error("decimal division by zero");

  /// a * 10^(-x) / b * 10^(-y) = a / b * 10^-(x-y)
  const int64_t s = int64_t{scale_} - other.scale_;
  if (!signum()) return big_decimal(big_integer{}, scale_normed(s, true));
  
  const big_integer gcd = n_.gcd(other.n_);
  big_integer numerator = n_.divide(gcd);
  big_integer denominator = other.n_.abs().divide(gcd);

  const big_integer one(1);
  const big_integer two(2);
  const big_integer five(5);
  const auto remove_factor = [&denominator, &one](const big_integer &factor) {
    int64_t count = 0;
    while (denominator != one) {
      auto result = denominator.divide_and_remainder(factor);
      if (result.second.signum()) break;
      denominator = std::move(result.first);
      ++count;
    }
    return count;
  };
  const int64_t twos = remove_factor(two);
  const int64_t fives = remove_factor(five);
  if (denominator != one) throw std::domain_error("non-terminating decimal expansion");

  const int64_t places = std::max(twos, fives);
  const int32_t scale = scale_normed(s + places, false);
  numerator = numerator.multiply(two.pow(places-twos)).multiply(five.pow(places-fives));
  if (other.signum() < 0) numerator = numerator.negate();
  return big_decimal(std::move(numerator), scale);
}

big_decimal big_decimal::divide(const big_decimal &other, rounding_mode mode) const {
  return divide_impl(other, scale_, mode).first;
}

big_decimal big_decimal::divide(const big_decimal &other, int32_t scale, rounding_mode mode) const { 
  return divide_impl(other, scale, mode).first; 
}

big_decimal big_decimal::divide(const big_decimal &other, math_context context) const {
  if (!context.p_) return divide(other);

  if (!other.signum()) throw std::domain_error("decimal division by zero");
  const int64_t s = int64_t{scale_} - other.scale_;
  if (!signum()) return big_decimal(big_integer{}, scale_normed(s, true));

  const std::string l = n_.abs().to_string();
  const std::string r = other.n_.abs().to_string();
  const int64_t e = static_cast<int64_t>(l.size()) - static_cast<int64_t>(r.size()) - s - (compare_digits(l, r) < 0);
  const int32_t scale = scale_normed(int64_t{context.p_} - 1 - e, false);
  
  auto result = divide_impl(other, scale, context.rm_);
  if (!result.second) return result.first.round(context);
  result.first.strip_zeros_to(scale_normed(s, true));
  return result.first;
}


std::string big_decimal::to_string(unsigned radix = 10) const {
  std::string res = signum() < 0 ? "-" : "";

  const std::string digits = n_.abs().to_string();
  const int64_t e = static_cast<int64_t>(digits.size()) - 1 - scale_;

  if (scale_ >= 0 && e >= -6) { /// express as plain, otherwise scientific
    if (scale_ <= 0) {
      res += digits;
      if (signum()) res.append(static_cast<std::size_t>(-int64_t{scale_}), '0');
    } else if (static_cast<std::size_t>(scale_) >= digits.size()) {
      res += "0.";
      res.append(static_cast<std::size_t>(scale_) - digits.size(), '0');
      res += digits;
    } else {
      const std::size_t point = digits.size() - static_cast<std::size_t>(scale_);
      res.append(digits, 0, point);
      res.push_back('.');
      res.append(digits, point, std::string::npos);
    }
    return res;
  }

  res.push_back(digits.front());
  if (digits.size() > 1) {
    res.push_back('.');
    res.append(digits, 1, std::string::npos);
  }
  res.push_back('E');
  if (e >= 0) res.push_back('+');
  res += std::to_string(e);
  return res;
}


int64_t big_decimal::parse_exponent(std::string_view value) {
  int sign = 1;
  if (!value.empty() && (value.front() == '-' || value.front() == '+')) {
    if (value.front() == '-') sign = -1;
    value.remove_prefix(1);
  }
  if (value.empty()) throw std::invalid_argument("missing decimal exponent");
  int64_t exponent = 0;
  for (char ch : value) {
    if (ch < '0' || ch > '9') throw std::invalid_argument("invalid decimal exponent");
    exponent = exponent * 10 + (ch - '0');
    if (exponent * sign < min_scale || exponent * sign > max_scale) {
      throw std::invalid_argument("decimal exponent out of range");
    }
  }
  return exponent * sign;
}


big_integer big_decimal::round_quotient(big_integer q, int sign, int half, rounding_mode mode) {
  bool inc = false;
  switch (mode) {
  case rounding_mode::up: inc = true; break;
  case rounding_mode::down: break;
  case rounding_mode::ceiling: inc = sign > 0; break;
  case rounding_mode::floor: inc = sign < 0; break;
  case rounding_mode::half_up: inc = half >= 0; break;
  case rounding_mode::half_down: inc = half > 0; break;
  case rounding_mode::half_even:
    inc = half > 0 || (half == 0 && q.remainder(big_integer(2)).signum() != 0);
    break;
  case rounding_mode::unnecessary: throw std::domain_error("rounding necessary");
  default: throw std::invalid_argument("invalid rounding mode");
  }
  return inc ? q.add(big_integer(sign)) : q;
}


int32_t big_decimal::scale_normed(int32_t s, bool f) {
  if (s >= min_scale && s <= max_scale) return static_cast<int32_t>(s);
  if (f) return s < min_scale ? min_scale : max_scale;
  throw std::overflow_error("decimal scale out of range");
}


int big_decimal::compare_digits(std::string_view left, std::string_view right) {
  for (std::size_t i = 0; i < std::max(left.size(), right.size()); ++i) {
    const char a = i < left.size() ? left[i] : '0';
    const char b = i < right.size() ? right[i] : '0';
    if (a != b) return a < b ? -1 : 1;
  }
  return 0;
}


big_integer big_decimal::n_scaled(int32_t scale) const {
  if (!signum() || scale == scale_) return n_;
  if (int64_t{scale} > (max_scale - 1) / 3) {  /// Todo: check overflow bound impl
    throw std::overflow_error("big int pow overflow");
  }
  return n_.multiply(big_integer(10).pow(int64_t{scale} - scale_));
}


void big_decimal::strip_zeros_to(int32_t target) {
  const big_integer ten(10);
  while (scale_ > target) {
    auto [q, r] = n_.divide_and_remainder(ten);
    if (r.signum()) break; /// if remainder != 0, then stop to prevent disgard digit that is not 0
    n_ = std::move(q);
    --scale_;
  }
}


std::pair<big_decimal, bool> big_decimal::divide_impl(const big_decimal &other, int32_t scale, rounding_mode mode) const 
{
  if (!other.signum()) throw std::domain_error("decimal division by zero");
  if (!signum()) return {big_decimal(big_integer{}, scale), true};
  const int sign = signum() * other.signum();
  const int64_t shift = int64_t{scale} + other.scale_ - scale_;
  big_integer numerator = n_;
  big_integer divisor = other.n_;
  if (shift > 0) {
    numerator = numerator.multiply(big_integer(10).pow(shift));
  } else if (shift < 0) {
    if (-shift > static_cast<int64_t>(precision())) {
      return {big_decimal(round_quotient({}, sign, -1, mode), scale), false};
    }
    divisor = divisor.multiply(big_integer(10).pow(-shift));
  }
  auto [q, r] = numerator.divide_and_remainder(divisor);
  const bool exact = r.signum() == 0;
  if (!exact) {
    q = round_quotient(std::move(q), sign, r.abs().multiply(big_integer(2)).compare_to(divisor.abs()), mode);
  }
  return {big_decimal(std::move(q), scale), exact};
}


} // namespace sdk::math