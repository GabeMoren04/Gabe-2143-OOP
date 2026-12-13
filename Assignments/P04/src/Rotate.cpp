// Rotate.cpp — YOU port your P03 version to Matrix<Color>.
//
// The constructor carries over unchanged. In apply(), build the result as
//   Grid result(newRows, newCols);
// and index with result(r, c) instead of result[r][c].

#include "Rotate.h"

#include <stdexcept>
#include <utility>

Rotate::Rotate(int degrees) : degrees_(degrees) {
    if (degrees_ != 0 && degrees_ != 90 && degrees_ != 180 && degrees_ != 270)
        throw std::invalid_argument("Rotate: degrees must be 0, 90, 180, or 270");
}

std::string Rotate::name() const {
    return "rotate(" + std::to_string(degrees_) + ")";
}

void Rotate::apply(Grid& pixels) {
    if (degrees_ == 0 || pixels.empty()) {
        return;
    }
    const int height = pixels.rows();
    const int width = pixels.cols();
    const bool quarterTurn = degrees_ != 180;
    Grid rotated(quarterTurn ? width : height, quarterTurn ? height : width);
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            if (degrees_ == 90) {
                rotated(col, height - 1 - row) = pixels(row, col);
            } else if (degrees_ == 180) {
                rotated(height - 1 - row, width - 1 - col) = pixels(row, col);
            } else {
                rotated(width - 1 - col, row) = pixels(row, col);
            }
        }
    }
    pixels = std::move(rotated);
}
