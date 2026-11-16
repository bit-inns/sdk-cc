#include "sdk/crypto/sha/sha3.h"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>


int main() {
  using namespace sdk::crypto::sha;

  std::string str;
  std::cout << "type the message: " << std::endl;
  if (!std::getline(std::cin, str)) return 1;
  
  uint8_t hash[32];
  sha3(
    sha3_set::sha3_256, 
    hash, reinterpret_cast<const uint8_t *>(str.data()), str.size()
  );
  std::cout << "SHA3-256: " << std::hex << std::setfill('0');
  for (uint8_t ch : hash) {
    std::cout << std::setw(2) << static_cast<unsigned char>(ch);
  }
  std::cout << "\n";
  return 0;
}