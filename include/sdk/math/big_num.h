#ifndef SDK_MATH_BIG_NUM_H
#define SDK_MATH_BIG_NUM_H

#include <algorithm>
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
  

class big_integer
{
private:

  int sign_;
  /// @brief most significant first
  std::vector<uint32_t> mag_;

public:
  
  big_integer() : sign_(0), mag_{} {};
  explicit big_integer(int64_t value) : sign_(0) {
    const uint64_t mag = value < 0 ? uint64_t{0} - static_cast<uint64_t>(value) : static_cast<uint64_t>(value);
    if (mag == 0) return;
    sign_ = value < 0 ? -1 : 1;
    if (mag >> 32) mag_.push_back(static_cast<uint32_t>(mag >> 32));
    mag_.push_back(static_cast<uint32_t>(mag));
  }
  explicit big_integer(std::string_view value, unsigned radix = 10) {
    if (radix < 2 || radix > 36) throw std::invalid_argument("invalid integer radix");
    int sign = 1;
    if (!value.empty() && (value.front() == '+' || value.front() == '-')) {
      sign = value.front() == '-' ? -1 : 1;
      value.remove_prefix(1);
    }
    if (value.empty()) throw std::invalid_argument("missing integer digits");
    for (char ch : value) {
      const unsigned d = digit(ch);
      if (d >= radix) throw std::invalid_argument("invalid integer digit");
      mag_push(radix, d);
    }
    sign_ = mag_.empty() ? 0 : sign;
  }
  big_integer(const big_integer &) = default;
  big_integer(big_integer &&other) noexcept
      : sign_(std::exchange(other.sign_, 0)), mag_(std::move(other.mag_)) {
    other.mag_.clear();
  }

  ~big_integer() = default;
  
  big_integer &operator=(const big_integer &) = default;  
  big_integer &operator=(big_integer &&other) noexcept {
    if (this != &other) {
      sign_ = std::exchange(other.sign_, 0);
      mag_ = std::move(other.mag_);
      other.mag_.clear();
    }
    return *this;
  }

  std::string to_string(unsigned radix = 10) const {
    if (radix < 2 || radix > 36) radix = 10;
    if (!sign_) return "0";
    big_integer t = abs();
    std::string result;
    while (t.sign_) result.push_back(digits_[t.mag_div(radix)]);
    if (sign_ < 0) result.push_back('-');
    std::reverse(result.begin(), result.end());
    return result;
  }
  
  int signum() const { return sign_; }

  big_integer abs() const {
    big_integer res = *this;
    if (res.sign_ < 0) res.sign_ = 1;
    return res;
  }

  big_integer negate() const {
    big_integer res = *this;
    res.sign_ = -res.sign_;
    return res;
  }

  int compare_to(const big_integer &other) const {
    if (sign_ != other.sign_) return sign_ < other.sign_ ? -1 : 1;
    return sign_ * mag_cmp(other);
  }

  big_integer add(const big_integer &other) const {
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

  big_integer subtract(const big_integer &other) const { return add(other.negate()); }
  
  big_integer multiply(const big_integer &other) const {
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

  big_integer divide(const big_integer &other) const { return divide_and_remainder(other).first; }

  big_integer remainder(const big_integer &other) const { return divide_and_remainder(other).second; }

  big_integer mod(const big_integer &n) const {
    if (n.sign_ <= 0) throw std::domain_error("modulus n must be positive");
    big_integer res = remainder(n);
    return res.sign_ < 0 ? res.add(n) : res;
  }

  big_integer pow(int64_t n) const {
    if (n < 0) throw std::domain_error("negative integer exponent n");
    big_integer res(1), b = *this;
    while (n) {
      if (n & 1) res = res.multiply(b);
      n >>= 1;
      if (n) b = b.multiply(b);
    }
    return res;
  }

  bool operator==(const big_integer &other) const { return compare_to(other) == 0; }
  std::strong_ordering operator<=>(const big_integer &other) const { return compare_to(other) <=> 0; }

private:

  static constexpr char digits_[] = "0123456789abcdefghijklmnopqrstuvwxyz";

private:

  static unsigned digit(char ch) {
    if (ch >= '0' && ch <= '9') return static_cast<unsigned>(ch - '0');
    if (ch >= 'a' && ch <= 'z') return static_cast<unsigned>(ch - 'a') + 10;
    if (ch >= 'A' && ch <= 'Z') return static_cast<unsigned>(ch - 'A') + 10;
    return 36;
  }

  void normalize() {
    auto iter = mag_.begin();
    while (iter != mag_.end() && *iter == 0) ++iter;
    mag_.erase(mag_.begin(), iter);
    if (mag_.empty()) sign_ = 0;
  }

  std::pair<big_integer, big_integer> divide_and_remainder(const big_integer &other) const {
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

  int mag_cmp(const big_integer &other) const {
    if (mag_.size() != other.mag_.size()) return mag_.size() < other.mag_.size() ? -1 : 1;
    for (std::size_t i = 0; i < mag_.size(); ++i) {
      if (mag_[i] != other.mag_[i]) return mag_[i] < other.mag_[i] ? -1 : 1;
    }
    return 0;
  }

  void mag_sub(const big_integer &other) {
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

  uint32_t mag_div(uint32_t divisor) {
    uint64_t remainder = 0;
    for (uint32_t &n : mag_) {
      const uint64_t dividend = (remainder << 32) | n;
      n = static_cast<uint32_t>(dividend / divisor);
      remainder = dividend % divisor;
    }
    normalize();
    return static_cast<uint32_t>(remainder);
  }

  void mag_push(uint32_t f, uint32_t n) {
    uint64_t c = n;
    for (size_t i = mag_.size(); i > 0; --i) {
      c += uint64_t{mag_[i-1]} * f;
      mag_[i-1] = static_cast<uint32_t>(c);
      c >>= 32;
    }
    if (c) mag_.insert(mag_.begin(), static_cast<uint32_t>(c));
  }

  uint32_t mag_at(size_t i) const { return i < mag_.size() ? mag_[mag_.size()-1-i] : 0; }
};


// class big_decimal
// {
// private:
  
//   big_integer n_;
//   int32_t scale_;

// public:

//   big_decimal() : scale_(0), n_{} {}
//   template<typename T>
//   requires is_float_or_double<T>
//   explicit big_decimal(T v) {
//     if (!std::isfinite(v)) throw std::invalid_argument("decimal requires a finite value");
//     if (!v) return;
//     constexpr int bits = std::numeric_limits<T>::digits;
//     int exponent = 0;
//     const T fraction = std::frexp(value, &exponent);
//     int64_t significand = static_cast<int64_t>(std::ldexp(fraction, bits));
//     exponent -= bits;
//     while (exponent < 0 && significand % 2 == 0) {
//       significand /= 2;
//       ++exponent;
//     }
//     n_ = big_integer(significand);
//     if (exponent < 0) {
//       scale_ = -exponent;
//       const big_integer five(5);
//       for (int i = 0; i < scale_; ++i) n_ = n_.multiply(five);
//     } else {
//       const big_integer two(2);
//       for (int i = 0; i < exponent; ++i) n_ = n_.multiply(two);
//     }
//   }

//   inline int signum() const { return n_.signum(); }

//   int32_t scale() const { return scale_; }

//   big_decimal abs() const { return big_decimal(n_.abs(), scale_); }

//   big_decimal negate() const { return big_decimal(n_.negate(), scale_); }

//   int compare_to(const big_decimal &other) {
//     int sign = signum();
//     if (sign != other.signum()) return sign < other.signum() ? -1 : 1;
//     if (!sign) return 0;


//   }

//   big_decimal add(const big_decimal &other) const {
//     // const int32_t scale = std::max(scale_, other.scale_);
//     // if (!signum() || scale == scale_) {
//     //   return 
//     // } else {
//     //   return big_decimal(n_(scale).add(other.coefficient_at_scale(scale)), scale);
//     // }
//   }

//   big_decimal subtract(const big_decimal &other) const { return add(other.negate()); }

// private:

//   static constexpr int32_t min_scale = std::numeric_limits<int32_t>::min();
//   static constexpr int32_t max_scale = std::numeric_limits<int32_t>::max();

// private:

//   explicit big_decimal(int64_t value) : n_(value), scale_(0) {}
//   explicit big_decimal(big_integer n, int32_t s = 0) : n_(std::move(n)), scale_(s) {}

// };


} // namespace sdk::math


#endif // #ifndef SDK_MATH_BIG_NUM_H