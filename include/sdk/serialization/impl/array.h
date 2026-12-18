#ifndef SDK_SERIALIZATION_IMPL_ARRAY_H
#define SDK_SERIALIZATION_IMPL_ARRAY_H

#include <array>
#include <string>

#include "sdk/serialization/deserializer.h"
#include "sdk/serialization/serializer.h"


namespace sdk::serialization
{


template<typename T, size_t len, class Serializer>
inline void serialize(Serializer &serializer, const std::array<T, len> &arr) {
  serializer(make_binary_data(arr.data(), len * sizeof(T)));
}

template<class Deserializer, typename T, size_t len>
inline void deserialize(Deserializer &deserializer, std::array<T, len> &arr) {
  deserializer(make_binary_data(arr.data(), len * sizeof(T)));
}


} // namespace sdk::serialization


#endif // #ifndef SDK_SERIALIZATION_IMPL_ARRAY_H