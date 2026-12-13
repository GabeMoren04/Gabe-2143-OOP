#include "FlipV.h"

#include <utility>

void FlipV::apply(Grid& pixels) {
    for (int row = 0; row < pixels.rows() / 2; ++row) {
        for (int col = 0; col < pixels.cols(); ++col) {
            std::swap(pixels(row, col), pixels(pixels.rows() - 1 - row, col));
        }
    }
}

std::string FlipV::name() const { return "flipV"; }
