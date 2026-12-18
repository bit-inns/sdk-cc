#ifndef SDK_SERIALIZATION_IMPL_NUMBER_H
#define SDK_SERIALIZATION_IMPL_NUMBER_H

#include <array>
#include <string>

#include "sdk/serialization/deserializer.h"
#include "sdk/serialization/serializer.h"


namespace sdk::serialization
{


template<typename T>
concept arithmetic = std::integral<T> || std::floating_point<T>;

template<arithmetic T>
inline void serialize(binary_serializer &serializer, const T &v) {
  serializer.write(std::addressof(v), sizeof(v));
}

template<arithmetic T>
inline void deserialize(binary_deserializer &deserializer, T &v) {
  deserializer.read(std::addressof(v), sizeof(v));
}


} // namespace sdk::serialization


#endif // #ifndef SDK_SERIALIZATION_IMPL_NUMBER_H