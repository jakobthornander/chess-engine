#include "tests.h"
#include <cstdint>
#include <iostream>

int main() {
    Board board;
    board.set_start_position();

    constexpr std::uint64_t expected[] = {1, 20, 400, 8902, 197281};
    bool passed = true;
    for (int depth = 0; depth <= 4; ++depth) {
        const auto nodes = perft(board, true, depth);
        std::cout << "Depth " << depth << ": " << nodes;
        if (nodes == expected[depth]) {
            std::cout << " PASS\n";
        } else {
            std::cout << " FAIL (expected " << expected[depth] << ")\n";
            passed = false;
        }
    }
    return passed ? 0 : 1;
}
