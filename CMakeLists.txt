cmake_minimum_required(VERSION 3.20)

project(sdk LANGUAGES CXX)


set(INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/include")


function(add_sdk_library NAME TYPE SCOPE STANDARD)
  set(SOURCES ${ARGN})
  list(TRANSFORM SOURCES PREPEND "src/${NAME}/")

  add_library(${NAME} ${TYPE} ${SOURCES})
  add_library(sdk::${NAME} ALIAS ${NAME})

  target_include_directories(${NAME} ${SCOPE} "${INCLUDE}")
  target_compile_features(${NAME} ${SCOPE} cxx_std_${STANDARD})
endfunction()


add_sdk_library(compat STATIC PUBLIC 23 
  byte_swap.cc endian.cc
)

add_sdk_library(crypto STATIC PUBLIC 23
  ctops.cc rand.cc
  aes/aes.cc
  hmac/hmac.cc
  mode/cbc.cc
  mlkem/mlkem.cc mlkem/ntt.cc mlkem/poly.cc mlkem/shake.cc
  sha/sha3.cc
)

add_sdk_library(execution INTERFACE INTERFACE 17)

add_sdk_library(math STATIC PUBLIC 23 
  big_num.cc
)

add_sdk_library(serialization INTERFACE INTERFACE 23)

add_sdk_library(tui STATIC PUBLIC 23 
  app.cc
  canvas.cc
  component.cc
  dispatcher.cc
  event.cc 
  parser.cc 
  terminal.cc

  components/input.cc 
  components/text.cc
  
  dom/container.cc 
  dom/text.cc 
  
  utils/color.cc
)


add_library(sdk INTERFACE)
add_library(bit-inns::sdk ALIAS sdk)
target_link_libraries(sdk INTERFACE 
  sdk::compat 
  sdk::crypto 
  sdk::execution
  sdk::math
  sdk::serialization
  sdk::tui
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

  add_executable(sdk_tui_test tests/tui/app.cc)
  target_link_libraries(sdk_tui_test PRIVATE sdk::tui)
  add_test(NAME sdk_tui COMMAND sdk_tui_test)
endif()