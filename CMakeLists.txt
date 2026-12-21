cmake_minimum_required(VERSION 3.16)
project(Rook64 LANGUAGES CXX)

add_library(rook64_core STATIC src/board.cpp src/engine.cpp)
target_compile_features(rook64_core PUBLIC cxx_std_17)
target_include_directories(rook64_core PUBLIC src/include)

add_executable(rook64 src/main.cpp)
target_link_libraries(rook64 PRIVATE rook64_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(rook64_tests tests/main.cpp tests/perft.cpp)
    target_link_libraries(rook64_tests PRIVATE rook64_core)
    add_test(NAME perft COMMAND rook64_tests)
endif()
