cmake_minimum_required(VERSION 3.20)

project(sdk LANGUAGES CXX)


set(INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/include")


add_library(ai STATIC
  src/ai/math.cc
)
add_library(sdk::ai ALIAS ai)
target_include_directories(ai PUBLIC "${INCLUDE}")
target_compile_features(ai PUBLIC cxx_std_23)


add_library(compat STATIC 
  src/compat/byte_swap.cc
  src/compat/endian.cc
)
add_library(sdk::compat ALIAS compat)
target_include_directories(compat PUBLIC "${INCLUDE}")
target_compile_features(compat PUBLIC cxx_std_23)


add_library(crypto STATIC
  src/crypto/ctops.cc
  src/crypto/rand.cc
  src/crypto/aes/aes.cc
  src/crypto/hmac/hmac.cc
  src/crypto/mlkem/mlkem.cc
  src/crypto/mode/cbc.cc
  src/crypto/mlkem/ntt.cc
  src/crypto/mlkem/poly.cc
  src/crypto/mlkem/shake.cc
  src/crypto/sha/sha3.cc
)
add_library(sdk::crypto ALIAS crypto)
target_include_directories(crypto PUBLIC "${INCLUDE}")
target_compile_features(crypto PUBLIC cxx_std_23)


add_library(execution INTERFACE)
add_library(sdk::execution ALIAS execution)
target_include_directories(execution INTERFACE "${INCLUDE}")
target_compile_features(execution INTERFACE cxx_std_17)


add_library(math STATIC
  src/math/big_num.cc  
)
add_library(sdk::math ALIAS math)
target_include_directories(math PUBLIC "${INCLUDE}")
target_compile_features(math PUBLIC cxx_std_23)


add_library(serialization INTERFACE)
add_library(sdk::serialization ALIAS serialization)
target_include_directories(serialization INTERFACE "${INCLUDE}")
target_compile_features(serialization INTERFACE cxx_std_23)


add_library(tui STATIC
  src/tui/app.cc
)
add_library(sdk::tui ALIAS tui)
target_include_directories(tui PUBLIC "${INCLUDE}")
target_compile_features(tui PUBLIC cxx_std_23)


add_library(sdk INTERFACE)
add_library(bit-inns::sdk ALIAS sdk)
target_link_libraries(sdk INTERFACE 
  sdk::ai
  sdk::compat 
  sdk::crypto 
  sdk::execution
  sdk::math
  sdk::serialization
)


option(SDK_BUILD_TESTS "Build SDK tests" OFF)
if(SDK_BUILD_TESTS)
  enable_testing()

  add_executable(sdk_aes_test tests/crypto/aes/aes.cc)
  target_link_libraries(sdk_aes_test PRIVATE sdk::crypto)
  add_test(NAME sdk_aes COMMAND sdk_aes_test)

  add_executable(sdk_hmac_test tests/crypto/hmac/hmac.cc)
  target_link_libraries(sdk_hmac_test PRIVATE sdk::crypto)
  add_test(NAME sdk_hmac COMMAND sdk_hmac_test)

  add_executable(sdk_cbc_test tests/crypto/mode/cbc.cc)
  target_link_libraries(sdk_cbc_test PRIVATE sdk::crypto)
  add_test(NAME sdk_cbc COMMAND sdk_cbc_test)

  add_executable(sdk_mlkem_test tests/crypto/mlkem/mlkem.cc)
  target_link_libraries(sdk_mlkem_test PRIVATE sdk::crypto)
  add_test(NAME sdk_mlkem COMMAND sdk_mlkem_test)

  add_executable(sdk_sha3_test tests/crypto/sha/sha3.cc)
  target_link_libraries(sdk_sha3_test PRIVATE sdk::crypto)
  add_test(NAME sdk_sha3 COMMAND sdk_sha3_test)

  add_executable(sdk_big_num_test tests/math/big_num.cc)
  target_link_libraries(sdk_big_num_test PRIVATE sdk::math)
  add_test(NAME sdk_big_num COMMAND sdk_big_num_test)
endif()
