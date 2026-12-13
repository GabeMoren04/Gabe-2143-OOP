#include "Rotate.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

Rotate::Rotate(int degrees) : degrees_(degrees) {
    if (degrees != 0 && degrees != 90 && degrees != 180 && degrees != 270) {
        throw std::invalid_argument("rotation must be 0, 90, 180, or 270 degrees");
    }
}

void Rotate::apply(Grid& pixels) {
    if (degrees_ == 0 || pixels.empty() || pixels.front().empty()) {
        return;
    }
    const auto height = pixels.size();
    const auto width = pixels.front().size();
    if (degrees_ == 180) {
        std::reverse(pixels.begin(), pixels.end());
        for (auto& row : pixels) {
            std::reverse(row.begin(), row.end());
        }
        return;
    }

    // Quarter turns swap the grid dimensions.
    Grid result(width, std::vector<Pixel>(height));
    for (std::size_t row = 0; row < height; ++row) {
        for (std::size_t col = 0; col < width; ++col) {
            if (degrees_ == 90) {
                result[col][height - 1 - row] = pixels[row][col];
            } else {
                result[width - 1 - col][row] = pixels[row][col];
            }
        }
    }
    pixels = std::move(result);
}

std::string Rotate::name() const {
    return "rotate(" + std::to_string(degrees_) + ")";
}
