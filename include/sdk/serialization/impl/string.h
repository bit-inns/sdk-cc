#ifndef SDK_SERIALIZATION_IMPL_STRING_H
#define SDK_SERIALIZATION_IMPL_STRING_H

#include <array>
#include <string>

#include "sdk/serialization/deserializer.h"
#include "sdk/serialization/serializer.h"


namespace sdk::serialization
{


template<class Serializer, class char_t, class traits, class alloc>
inline void serialize(Serializer &serializer, const std::basic_string<char_t, traits, alloc> &str) {
  serializer(make_size_tag(str.size()));
  serializer(make_binary_data(str.data(), str.size() * sizeof(char_t)));
}

template<class Deserializer, class char_t, class traits, class alloc>
inline void deserialize(Deserializer &deserializer, std::basic_string<char_t, traits, alloc> &str) {
  auto tag = make_size_tag(size_t{});
  deserializer(tag);
  str.resize(tag.size_);
  deserializer(make_binary_data(const_cast<char_t*>(str.data()), str.size() * sizeof(char_t)) );
}


} // namespace sdk::serialization


#endif // #ifndef SDK_SERIALIZATION_IMPL_STRING_H