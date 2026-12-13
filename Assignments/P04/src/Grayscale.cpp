#include "Grayscale.h"

void Grayscale::apply(Grid& pixels) {
    pixels.forEach([](Color& color) { color = Color::gray(color.luminance()); });
}

std::string Grayscale::name() const { return "grayscale"; }
