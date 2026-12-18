#ifndef SDK_SERIALIZATION_IMPL_BINARY_H
#define SDK_SERIALIZATION_IMPL_BINARY_H

#include <array>
#include <cstdint>
#include <string>
#include <utility>

#include "sdk/serialization/deserializer.h"
#include "sdk/serialization/serializer.h"


namespace sdk::serialization
{


template<typename T>
struct binary_data 
{
  typedef std::conditional_t<
    std::is_const_v<std::remove_pointer_t<std::remove_reference_t<T>>>, 
    const void*, 
    void*
  > storage_type;

  storage_type data_;
  uint64_t size_;

  binary_data(T&& d, uint64_t s) : data_(std::forward<T>(d)), size_(s) {}
};

template<class T>
inline binary_data<T> make_binary_data(T &&data, size_t size) {
  return {std::forward<T>(data), size};
}

template<typename T>
void serialize(binary_serializer &serializer, const binary_data<T> &d) {
  serializer.write(d.data_, static_cast<std::streamsize>(d.size_));
}

template<typename T>
void deserialize(binary_deserializer &deserializer, binary_data<T> &d) {
  deserializer.read(d.data_, static_cast<std::streamsize>(d.size_));
}


} // namespace sdk::serialization


#endif // #ifndef SDK_SERIALIZATION_IMPL_BINARY_H