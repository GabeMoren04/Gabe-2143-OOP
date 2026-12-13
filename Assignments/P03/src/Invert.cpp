#include "Invert.h"

void Invert::apply(Grid& pixels) {
    for (auto& row : pixels) {
        for (auto& pixel : row) {
            pixel = {255 - pixel.r, 255 - pixel.g, 255 - pixel.b};
        }
    }
}

std::string Invert::name() const {
    return "invert";
}
