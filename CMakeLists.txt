cmake_minimum_required(VERSION 3.16)
project(P45Theme VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(p45theme_core
  src/core/canvas.cpp
  src/core/color.cpp
  src/core/hash.cpp
  src/theme/builder.cpp
  src/theme/icons.cpp
  src/theme/layout.cpp
  src/theme/manifest.cpp
  src/theme/palette.cpp
  src/theme/validate.cpp
  src/capi/p45theme_c.cpp
  src/util/text.cpp)
target_include_directories(p45theme_core PUBLIC include)
target_compile_options(p45theme_core PRIVATE -Wall -Wextra -Wpedantic)
add_executable(p45theme src/cli/main.cpp)
target_link_libraries(p45theme PRIVATE p45theme_core)
target_compile_options(p45theme PRIVATE -Wall -Wextra -Wpedantic)
enable_testing()
add_executable(p45theme_tests tests/test_main.cpp)
target_link_libraries(p45theme_tests PRIVATE p45theme_core)
target_compile_options(p45theme_tests PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME p45theme_tests COMMAND p45theme_tests)
