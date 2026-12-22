cmake_minimum_required(VERSION 3.16)
project(Chess-Bot LANGUAGES CXX)

add_library(chess_bot_core STATIC
    src/board.cpp
    src/movegen.cpp
    src/eval.cpp
    src/search.cpp
)
target_compile_features(chess_bot_core PUBLIC cxx_std_17)
target_include_directories(chess_bot_core PUBLIC include)

add_executable(chess_bot src/main.cpp)
target_link_libraries(chess_bot PRIVATE chess_bot_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(chess_bot_tests tests/main.cpp tests/perft.cpp)
    target_link_libraries(chess_bot_tests PRIVATE chess_bot_core)
    add_test(NAME perft COMMAND chess_bot_tests)
endif()
