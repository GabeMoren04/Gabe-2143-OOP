#include "Image.h"

#include "stb_image.h"
#include "stb_image_write.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <limits>
#include <memory>
#include <stdexcept>

Image::Image(int width, int height) {
    if (width < 1 || height < 1) {
        throw std::invalid_argument("image width and height must both be positive");
    }
    pixels_.resize(static_cast<std::size_t>(height),
                   std::vector<Pixel>(static_cast<std::size_t>(width)));
}

Image Image::load(const std::string& filename) {
    int width = 0;
    int height = 0;
    int originalChannels = 0;
    const std::unique_ptr<unsigned char, decltype(&stbi_image_free)> bytes(
        stbi_load(filename.c_str(), &width, &height, &originalChannels, STBI_rgb),
        &stbi_image_free);
    if (!bytes) {
        throw std::runtime_error("cannot read image '" + filename + "'");
    }

    Image image(width, height);
    const unsigned char* channels = bytes.get();
    for (auto& row : image.pixels_) {
        for (Pixel& pixel : row) {
            pixel = {channels[0], channels[1], channels[2]};
            channels += 3;
        }
    }
    return image;
}

void Image::save(const std::string& filename, int jpegQuality) const {
    const int columns = width();
    const int rows = height();
    const std::string error = "cannot write image '" + filename + "'";
    if (columns < 1 || rows < 1 || columns > std::numeric_limits<int>::max() / 3) {
        throw std::runtime_error(error + ": invalid dimensions");
    }

    std::vector<unsigned char> bytes;
    const auto stride = static_cast<std::size_t>(columns) * 3;
    if (static_cast<std::size_t>(rows) > bytes.max_size() / stride) {
        throw std::runtime_error(error + ": image is too large");
    }
    bytes.reserve(static_cast<std::size_t>(rows) * stride);
    for (const auto& row : pixels_) {
        if (row.size() != static_cast<std::size_t>(columns)) {
            throw std::runtime_error(error + ": rows have different widths");
        }
        for (const Pixel& pixel : row) {
            bytes.push_back(static_cast<unsigned char>(std::clamp(pixel.r, 0, 255)));
            bytes.push_back(static_cast<unsigned char>(std::clamp(pixel.g, 0, 255)));
            bytes.push_back(static_cast<unsigned char>(std::clamp(pixel.b, 0, 255)));
        }
    }

    auto extension = std::filesystem::path(filename).extension().string();
    std::transform(extension.begin(), extension.end(), extension.begin(),
                   [](unsigned char ch) { return std::tolower(ch); });
    int written = 0;
    if (extension == ".jpg" || extension == ".jpeg") {
        written = stbi_write_jpg(filename.c_str(), columns, rows, 3, bytes.data(),
                                 std::clamp(jpegQuality, 1, 100));
    } else if (extension == ".bmp") {
        written = stbi_write_bmp(filename.c_str(), columns, rows, 3, bytes.data());
    } else {
        written = stbi_write_png(filename.c_str(), columns, rows, 3, bytes.data(), columns * 3);
    }
    if (!written) {
        throw std::runtime_error(error);
    }
}

int Image::width() const {
    return pixels_.empty() ? 0 : static_cast<int>(pixels_.front().size());
}

int Image::height() const {
    return static_cast<int>(pixels_.size());
}

Pixel& Image::at(int row, int col) {
    return const_cast<Pixel&>(static_cast<const Image&>(*this).at(row, col));
}

const Pixel& Image::at(int row, int col) const {
    if (row < 0 || row >= height() || col < 0 ||
        static_cast<std::size_t>(col) >= pixels_[row].size()) {
        throw std::out_of_range("pixel (" + std::to_string(row) + ", " +
                                std::to_string(col) + ") is outside the image");
    }
    return pixels_[row][col];
}

Grid& Image::pixels() { return pixels_; }
const Grid& Image::pixels() const { return pixels_; }

void Image::toGrayscale() {
    for (auto& row : pixels_) {
        for (Pixel& pixel : row) {
            const int gray = static_cast<int>(
                0.299 * pixel.r + 0.587 * pixel.g + 0.114 * pixel.b);
            pixel = {gray, gray, gray};
        }
    }
}

std::ostream& operator<<(std::ostream& out, const Image& image) {
    return out << "Image(" << image.width() << " x " << image.height() << ')';
}
