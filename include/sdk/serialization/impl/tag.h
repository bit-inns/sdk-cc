#ifndef SDK_SERIALIZATION_IMPL_TAG_H
#define SDK_SERIALIZATION_IMPL_TAG_H

#include <string>

#include "sdk/serialization/deserializer.h"
#include "sdk/serialization/serializer.h"


namespace sdk::serialization
{


template<typename T>
struct size_tag 
{
  typedef std::conditional_t<std::is_lvalue_reference_v<T>, T, std::decay_t<T>> storage_type;

  storage_type size_;

  size_tag(T &&sz) : size_(std::forward<T>(sz)) {}

  size_tag &operator=(const size_tag&) = delete;
};

template<class T>
inline size_tag<T> make_size_tag(T sz) { return {std::forward<T>(sz)}; }

template<typename T>
void serialize(binary_serializer &serializer, const size_tag<T> &tag) {
  serializer(tag.size_);
}

template<typename T>
void deserialize(binary_deserializer &deserializer, size_tag<T> &tag) {
  deserializer(tag.size_);
}


} // namespace sdk::serialization


#endif // #ifndef SDK_SERIALIZATION_IMPL_TAG_H