#ifndef SDK_SERIALIZATION_IMPL_UNORDERED_MAP_H
#define SDK_SERIALIZATION_IMPL_UNORDERED_MAP_H

#include <unordered_map>

#include "sdk/serialization/impl/number.h"
#include "sdk/serialization/impl/tag.h"


namespace sdk::serialization
{


template<class Serializer, class Key, class T, class Hash, class Equal, class Alloc>
inline void serialize(Serializer &serializer, const std::unordered_map<Key, T, Hash, Equal, Alloc> &map) {
  serializer(make_size_tag(map.size()));
  for(const auto &[key, value] : map) {
    serializer(key, value);
  }
}

template<class Deserializer, class Key, class T, class Hash, class Equal, class Alloc>
inline void deserialize(Deserializer &deserializer, std::unordered_map<Key, T, Hash, Equal, Alloc> &map) {
  auto tag = make_size_tag(size_t{});
  deserializer(tag);
  map.clear();
  map.reserve(tag.size_);
  for(size_t i = 0; i < tag.size_; ++i) {
    Key key{};
    T value{};
    deserializer(key, value);
    map.emplace(std::move(key), std::move(value));
  }
}


} // namespace sdk::serialization


#endif // #ifndef SDK_SERIALIZATION_IMPL_UNORDERED_MAP_H
