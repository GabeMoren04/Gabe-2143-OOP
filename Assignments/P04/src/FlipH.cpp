#include "FlipH.h"

#include <utility>

void FlipH::apply(Grid& pixels) {
    for (int row = 0; row < pixels.rows(); ++row) {
        for (int col = 0; col < pixels.cols() / 2; ++col) {
            std::swap(pixels(row, col), pixels(row, pixels.cols() - 1 - col));
        }
    }
}

std::string FlipH::name() const { return "flipH"; }
