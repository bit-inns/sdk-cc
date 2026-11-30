#include "sdk/math/big_num.h"

#include <cassert>
#include <iostream>


int main() {
  using sdk::math::big_integer;


  const big_integer a("79228162514264337593543950335");
  const std::string sum = a.add(big_integer(1)).to_string();

  std::cout << a.to_string() << " + 1 = " << sum << '\n';

  const big_integer b(-17);
  assert(b.divide(big_integer(5)).to_string() == "-3");
  assert(b.remainder(big_integer(5)).to_string() == "-2");
}