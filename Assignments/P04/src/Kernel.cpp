#include "Kernel.h"

#include <numeric>
#include <stdexcept>
#include <utility>

Kernel::Kernel(Matrix<double> weights) : weights_(std::move(weights)) {
    if (weights_.rows() != weights_.cols() || size() < 3 || size() % 2 == 0) {
        throw std::invalid_argument("kernel must be square with an odd side of at least 3");
    }
}

int Kernel::size() const { return weights_.rows(); }
double Kernel::operator()(int r, int c) const { return weights_(r, c); }
double Kernel::sum() const { return std::accumulate(weights_.begin(), weights_.end(), 0.0); }

Kernel Kernel::identity() {
    return Kernel(Matrix<double>(3, 3, {0, 0, 0, 0, 1, 0, 0, 0, 0}));
}

Kernel Kernel::boxBlur() { return Kernel(Matrix<double>(3, 3, 1.0 / 9.0)); }

Kernel Kernel::gaussianBlur() {
    Matrix<double> weights(3, 3, {1, 2, 1, 2, 4, 2, 1, 2, 1});
    weights.forEach([](double& weight) { weight /= 16.0; });
    return Kernel(std::move(weights));
}

Kernel Kernel::gaussianBlur5() {
    // The outer product of [1, 4, 6, 4, 1] with itself sums to 256.
    Matrix<double> weights(5, 5, {1,  4,  6,  4, 1,
                                 4, 16, 24, 16, 4,
                                 6, 24, 36, 24, 6,
                                 4, 16, 24, 16, 4,
                                 1,  4,  6,  4, 1});
    return Kernel(weights.map([](double weight) { return weight / 256.0; }));
}

Kernel Kernel::sharpen() {
    return Kernel(Matrix<double>(3, 3, {0, -1, 0, -1, 5, -1, 0, -1, 0}));
}

Kernel Kernel::edgeDetect() {
    return Kernel(Matrix<double>(3, 3, {-1, -1, -1, -1, 8, -1, -1, -1, -1}));
}

Kernel Kernel::emboss() {
    return Kernel(Matrix<double>(3, 3, {-2, -1, 0, -1, 1, 1, 0, 1, 2}));
}

std::ostream& operator<<(std::ostream& out, const Kernel& kernel) {
    return out << kernel.weights_;
}
