#include "sdk/math/big_num.h"


namespace sdk::math
{


big_integer::big_integer() : sign_(0), mag_{} {};

big_integer::big_integer(int64_t value) : sign_(0) {
  const uint64_t mag = value < 0 ? -static_cast<uint64_t>(value) : static_cast<uint64_t>(value);
  if (mag == 0) return;
  sign_ = value < 0 ? -1 : 1;
  if (mag >> 32) { mag_.push_back(static_cast<uint32_t>(mag >> 32)); }
  mag_.push_back(static_cast<uint32_t>(mag));
}

big_integer::big_integer(std::string_view value, unsigned radix) {
  if (radix < 2 || radix > 36) { throw std::invalid_argument("invalid integer radix"); }
  int sign = 1;
  if (!value.empty() && (value.front() == '+' || value.front() == '-')) {
    sign = value.front() == '-' ? -1 : 1;
    value.remove_prefix(1);
  }
  if (value.empty()) { throw std::invalid_argument("missing integer digits"); }
  for (char ch : value) {
    const unsigned d = digit(ch);
    if (d >= radix) { throw std::invalid_argument("invalid integer digit"); }
    mag_push(radix, d);
  }
  sign_ = mag_.empty() ? 0 : sign;
}

big_integer::big_integer(big_integer &&other) noexcept
    : sign_(std::exchange(other.sign_, 0)), mag_(std::move(other.mag_)) {
  other.mag_.clear();
}


big_integer &big_integer::operator=(big_integer &&other) noexcept {
  if (this != &other) {
    sign_ = std::exchange(other.sign_, 0);
    mag_ = std::move(other.mag_);
    other.mag_.clear();
  }
  return *this;
}


bool big_integer::operator==(const big_integer &other) const { return compare_to(other) == 0; }


std::strong_ordering big_integer::operator<=>(const big_integer &other) const { return compare_to(other) <=> 0; }


std::string big_integer::to_string(unsigned radix) const {
  if (radix < 2 || radix > 36) { radix = 10; }
  if (!sign_) { return "0"; }
  big_integer t = abs();
  std::string res;
  while (t.sign_) {
    res.push_back(digits_[t.mag_div(radix)]);
  }
  if (sign_ < 0) { res.push_back('-'); }
  std::reverse(res.begin(), res.end());
  return res;
}


int big_integer::signum() const { return sign_; }


big_integer big_integer::abs() const {
  big_integer res = *this;
  if (res.sign_ < 0) res.sign_ = 1;
  return res;
}


big_integer big_integer::negate() const {
  big_integer res = *this;
  res.sign_ = -res.sign_;
  return res;
}


int big_integer::compare_to(const big_integer &other) const {
  if (sign_ != other.sign_) return sign_ < other.sign_ ? -1 : 1;
  return sign_ * mag_cmp(other);
}


big_integer big_integer::add(const big_integer &other) const {
  if (!sign_) return other;
  if (!other.sign_) return *this;
  if (sign_ == other.sign_) {
    big_integer res;
    res.sign_ = sign_;
    res.mag_.resize(std::max(mag_.size(), other.mag_.size()));
    uint64_t c = 0;
    for (size_t i = 0; i < res.mag_.size(); ++i) {
      c += uint64_t{mag_at(i)} + other.mag_at(i);
      res.mag_[res.mag_.size()-1-i] = static_cast<uint32_t>(c);
      c >>= 32;
    }
    if (c) res.mag_.insert(res.mag_.begin(), static_cast<uint32_t>(c));
    return res;
  } else {
    if (mag_cmp(other) < 0) {
      big_integer res = other;
      res.mag_sub(*this);
      return res;
    }
    big_integer res = *this;
    res.mag_sub(other);
    return res;
  }
}


big_integer big_integer::subtract(const big_integer &other) const { return add(other.negate()); }


big_integer big_integer::multiply(const big_integer &other) const {
  if (!sign_ || !other.sign_) return {};
  
  big_integer res;
  res.sign_ = sign_ * other.sign_;
  res.mag_.resize(mag_.size() + other.mag_.size());

  for (std::size_t i = mag_.size(); i > 0; --i) {
    uint64_t c = 0;
    for (std::size_t j = other.mag_.size(); j > 0; --j) {
      c += uint64_t{mag_[i-1]} * other.mag_[j-1] + res.mag_[i+j-1];
      res.mag_[i+j-1] = static_cast<uint32_t>(c);
      c >>= 32;
    }
    res.mag_[i-1] = static_cast<uint32_t>(c);
  }
  res.normalize();
  return res;
}


big_integer big_integer::divide(const big_integer &other) const { return divide_and_remainder(other).first; }


big_integer big_integer::remainder(const big_integer &other) const { return divide_and_remainder(other).second; }


big_integer big_integer::mod(const big_integer &n) const {
  if (n.sign_ <= 0) throw std::domain_error("modulus n must be positive");
  big_integer res = remainder(n);
  return res.sign_ < 0 ? res.add(n) : res;
}


big_integer big_integer::pow(int64_t n) const {
  if (n < 0) throw std::domain_error("negative integer exponent n");
  big_integer res(1), b = *this;
  while (n) {
    if (n & 1) res = res.multiply(b);
    n >>= 1;
    if (n) b = b.multiply(b);
  }
  return res;
}


big_integer big_integer::gcd(const big_integer &other) const {
  big_integer l = abs(), r = other.abs();
  while (r.sign_) {
    big_integer remainder = l.remainder(r);
    l = std::move(r);
    r = std::move(remainder);
  }
  return l;
}


unsigned big_integer::digit(char ch) {
  if (ch >= '0' && ch <= '9') return static_cast<unsigned>(ch - '0');
  if (ch >= 'a' && ch <= 'z') return static_cast<unsigned>(ch - 'a') + 10;
  if (ch >= 'A' && ch <= 'Z') return static_cast<unsigned>(ch - 'A') + 10;
  return 36;
}


void big_integer::normalize() {
  auto iter = mag_.begin();
  while (iter != mag_.end() && *iter == 0) ++iter;
  mag_.erase(mag_.begin(), iter);
  if (mag_.empty()) sign_ = 0;
}


std::pair<big_integer, big_integer> big_integer::divide_and_remainder(const big_integer &other) const {
  if (!other.sign_) throw std::domain_error("integer division by zero");

  if (mag_cmp(other) < 0) return {{}, *this};

  big_integer q, r;
  if (other.mag_.size() == 1) {
    q = abs();
    r = big_integer(q.mag_div(other.mag_.front()));
  } else {
    q.mag_.resize(mag_.size());
    for (std::size_t i = 0; i < mag_.size(); ++i) {
      for (unsigned bit = 32; bit > 0; --bit) {
        const uint32_t mask = uint32_t{1} << (bit - 1);
        r.mag_push(2, (mag_[i] & mask) != 0);
        if (r.mag_cmp(other) >= 0) {
          r.mag_sub(other);
          q.mag_[i] |= mask;
        }
      }
    }
  }
  q.sign_ = sign_ * other.sign_;
  q.normalize();
  r.sign_ = r.mag_.empty() ? 0 : sign_;

  return {std::move(q), std::move(r)};
}


int big_integer::mag_cmp(const big_integer &other) const {
  if (mag_.size() != other.mag_.size()) return mag_.size() < other.mag_.size() ? -1 : 1;
  for (std::size_t i = 0; i < mag_.size(); ++i) {
    if (mag_[i] != other.mag_[i]) return mag_[i] < other.mag_[i] ? -1 : 1;
  }
  return 0;
}


void big_integer::mag_sub(const big_integer &other) {
  uint64_t b = 0;
  for (std::size_t i = 0; i < mag_.size(); ++i) {
    const uint64_t subtrahend = uint64_t{other.mag_at(i)} + b;
    uint32_t &n = mag_[mag_.size()-1-i];
    const uint64_t difference = uint64_t{n} - subtrahend;
    b = n < subtrahend;
    n = static_cast<uint32_t>(difference);
  }
  normalize();
}


uint32_t big_integer::mag_div(uint32_t divisor) {
  uint64_t remainder = 0;
  for (uint32_t &n : mag_) {
    const uint64_t dividend = (remainder << 32) | n;
    n = static_cast<uint32_t>(dividend / divisor);
    remainder = dividend % divisor;
  }
  normalize();
  return static_cast<uint32_t>(remainder);
}


void big_integer::mag_push(uint32_t f, uint32_t n) {
  uint64_t c = n;
  for (size_t i = mag_.size(); i > 0; --i) {
    c += uint64_t{mag_[i-1]} * f;
    mag_[i-1] = static_cast<uint32_t>(c);
    c >>= 32;
  }
  if (c) mag_.insert(mag_.begin(), static_cast<uint32_t>(c));
}


uint32_t big_integer::mag_at(size_t i) const { return i < mag_.size() ? mag_[mag_.size()-1-i] : 0; }


big_decimal::big_decimal(std::string_view value) : scale_(0) {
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


big_decimal big_decimal::set_scale(int32_t scale, rounding_mode mode) const {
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


std::string big_decimal::to_string(unsigned radix) const {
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