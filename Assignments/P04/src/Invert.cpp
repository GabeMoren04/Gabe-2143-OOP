#include "Invert.h"

void Invert::apply(Grid& pixels) {
    const Color white = Color::gray(255);
    pixels.forEach([white](Color& color) { color = white - color; });
}

std::string Invert::name() const { return "invert"; }
