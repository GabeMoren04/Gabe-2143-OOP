#include "Color.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
int hexDigit(char digit) {
    if (digit >= '0' && digit <= '9') {
        return digit - '0';
    }
    if (digit >= 'a' && digit <= 'f') {
        return digit - 'a' + 10;
    }
    if (digit >= 'A' && digit <= 'F') {
        return digit - 'A' + 10;
    }
    throw std::invalid_argument("color must contain six hexadecimal digits");
}
} // namespace

Color::Color() = default;

Color::Color(int red, int green, int blue)
    : r_(clamp(red)), g_(clamp(green)), b_(clamp(blue)) {}

int Color::clamp(int value) { return std::clamp(value, 0, 255); }
Color Color::gray(int level) { return Color(level, level, level); }

Color Color::fromHex(const std::string& hex) {
    const std::size_t start = !hex.empty() && hex.front() == '#' ? 1 : 0;
    if (hex.size() != start + 6) {
        throw std::invalid_argument("color must contain six hexadecimal digits");
    }
    const auto channel = [&](std::size_t offset) {
        return 16 * hexDigit(hex[start + offset]) + hexDigit(hex[start + offset + 1]);
    };
    return Color(channel(0), channel(2), channel(4));
}

Color Color::fromHSL(double hue, double saturation, double lightness) {
    if (!std::isfinite(hue) || !std::isfinite(saturation) ||
        !std::isfinite(lightness) || saturation < 0.0 || saturation > 1.0 ||
        lightness < 0.0 || lightness > 1.0) {
        throw std::invalid_argument("HSL requires a finite hue and saturation/lightness in [0, 1]");
    }
    hue = std::fmod(hue, 360.0);
    if (hue < 0.0) {
        hue += 360.0;
    }

    const double chroma = (1.0 - std::abs(2.0 * lightness - 1.0)) * saturation;
    const double sector = hue / 60.0;
    const double intermediate = chroma * (1.0 - std::abs(std::fmod(sector, 2.0) - 1.0));
    const double offset = lightness - chroma / 2.0;
    const auto channel = [offset](double value) {
        return static_cast<int>(std::lround((value + offset) * 255.0));
    };
    const int high = channel(chroma);
    const int middle = channel(intermediate);
    const int low = channel(0.0);
    switch (static_cast<int>(sector) % 6) {
        case 0: return Color(high, middle, low);
        case 1: return Color(middle, high, low);
        case 2: return Color(low, high, middle);
        case 3: return Color(low, middle, high);
        case 4: return Color(middle, low, high);
        default: return Color(high, low, middle);
    }
}

int Color::r() const { return r_; }
int Color::g() const { return g_; }
int Color::b() const { return b_; }

int Color::operator[](int channel) const {
    switch (channel) {
        case 0: return r_;
        case 1: return g_;
        case 2: return b_;
        default: throw std::out_of_range("color channel index must be 0, 1, or 2");
    }
}

int Color::luminance() const {
    return static_cast<int>(std::lround(0.299 * r_ + 0.587 * g_ + 0.114 * b_));
}

Color Color::operator+(const Color& other) const {
    return Color(r_ + other.r_, g_ + other.g_, b_ + other.b_);
}

Color Color::operator-(const Color& other) const {
    return Color(r_ - other.r_, g_ - other.g_, b_ - other.b_);
}

Color Color::operator+(int delta) const {
    // Larger magnitudes already saturate every possible channel.
    delta = std::clamp(delta, -255, 255);
    return Color(r_ + delta, g_ + delta, b_ + delta);
}

Color Color::operator*(double factor) const {
    if (std::isnan(factor)) {
        throw std::invalid_argument("color scale cannot be NaN");
    }
    factor = std::clamp(factor, 0.0, 255.0);
    const auto scale = [factor](int channel) {
        return static_cast<int>(std::lround(channel * factor));
    };
    return Color(scale(r_), scale(g_), scale(b_));
}

Color operator*(double factor, const Color& color) { return color * factor; }

bool Color::operator==(const Color& other) const {
    return r_ == other.r_ && g_ == other.g_ && b_ == other.b_;
}

bool Color::operator!=(const Color& other) const { return !(*this == other); }

std::ostream& operator<<(std::ostream& out, const Color& color) {
    return out << "rgb(" << color.r_ << ", " << color.g_ << ", " << color.b_ << ')';
}
