// Tests.cpp — unit tests for Matrix, Color, Kernel, and Pipeline.
//
// The tests marked PROVIDED are written for you; they fail until your
// code is right, so use them as a checklist. Then write your own in the
// YOUR TESTS section (see the README for how many and what kind).
//
//   ./build/imgtool --test

#include "Tests.h"

#include "Color.h"
#include "FilterFactory.h"
#include "Kernel.h"
#include "Matrix.h"
#include "Pipeline.h"
#include "Test.h"

#include <sstream>
#include <stdexcept>
#include <string>

namespace {

void provided(TestReport& t) {
    // ---- Matrix<int> ----
    Matrix<int> m(2, 3, {1, 2, 3,
                         4, 5, 6});
    t.check("Matrix rows", m.rows(), 2);
    t.check("Matrix cols", m.cols(), 3);
    t.check("Matrix at(1, 2)", m.at(1, 2), 6);
    t.checkThrows<std::out_of_range>("Matrix at(2, 0) throws", [&] { m.at(2, 0); });
    t.checkThrows<std::invalid_argument>("Matrix wrong value count throws",
                                         [] { Matrix<int>(2, 2, {1, 2, 3}); });

    Matrix<int> doubled = m;
    doubled.forEach([](int& x) { x *= 2; });
    t.check("Matrix forEach doubles", doubled, Matrix<int>(2, 3, {2, 4, 6, 8, 10, 12}));

    // ---- Color ----
    t.check("Color clamps in constructor", Color(300, -5, 128), Color(255, 0, 128));
    t.check("Color + int clamps", Color(250, 10, 0) + 10, Color(255, 20, 10));
    t.check("Color * 0.5", Color(200, 100, 51) * 0.5, Color(100, 50, 26));
    t.check("Color fromHex", Color::fromHex("#ff8000"), Color(255, 128, 0));
    t.checkThrows<std::invalid_argument>("Color fromHex bad input throws",
                                         [] { Color::fromHex("#ff80"); });
    t.check("Color operator[] green", Color(1, 2, 3)[1], 2);

    // ---- Kernel ----
    t.checkNear("sharpen sums to 1", Kernel::sharpen().sum(), 1.0);
    t.checkNear("edgeDetect sums to 0", Kernel::edgeDetect().sum(), 0.0);
    t.checkThrows<std::invalid_argument>("2x2 kernel throws",
                                         [] { Kernel(Matrix<double>(2, 2)); });

    // ---- Pipeline (Composite) ----
    auto inner = std::make_unique<Pipeline>("inner");
    inner->add(FilterFactory::create({"invert", 0}));
    Pipeline outer("outer");
    outer.add(FilterFactory::create({"brighten", 10}));
    outer.add(std::move(inner));
    t.check("nested pipeline name", outer.name(),
            std::string("outer[brighten(10) -> inner[invert]]"));

    Grid g(1, 1, Color(0, 0, 0));
    outer.apply(g);   // brighten 10 -> (10,10,10), invert -> (245,245,245)
    t.check("nested pipeline applies in order", g(0, 0), Color(245, 245, 245));
}

void yours(TestReport& t) {
    Matrix<double> weights(2, 2, {0.25, 0.5, 0.75, 1.0});
    weights.forEach([](double& weight) { weight *= 2; });
    t.checkNear("Matrix<double> mutates weights", weights.at(1, 0), 1.5);
    const Matrix<Color> colors(1, 2, {Color(10, 20, 30), Color(40, 50, 60)});
    t.check("Matrix<Color> const access", colors.at(0, 1), Color(40, 50, 60));
    t.check("Default matrix is empty", Matrix<int>().empty(), true);
    t.check("Zero-column matrix is empty", Matrix<int>(2, 0).empty(), true);
    t.check("Matrix equality checks shape", Matrix<int>(1, 2, 4) == Matrix<int>(2, 1, 4), false);
    t.checkThrows<std::out_of_range>("Matrix rejects negative index", [&] { colors.at(0, -1); });
    t.checkThrows<std::invalid_argument>("Matrix rejects negative shape",
                                        [] { Matrix<int>(-1, 2, {1, 2}); });
    std::ostringstream matrixText;
    matrixText << Matrix<int>(2, 2, {1, 2, 3, 4});
    t.check("Matrix stream format", matrixText.str(), std::string("[1, 2]\n[3, 4]"));

    const Color sample(240, 30, 1);
    t.check("Color default is black", Color(), Color(0, 0, 0));
    t.check("Color addition saturates high", sample + Color(30, 5, 1), Color(255, 35, 2));
    t.check("Color subtraction saturates low", sample - Color(10, 50, 1), Color(230, 0, 0));
    t.check("Color plus negative delta", sample + (-35), Color(205, 0, 0));
    t.check("Color scaled high", sample * 2.0, Color(255, 60, 2));
    t.check("Color scaled on the left", 0.5 * sample, Color(120, 15, 1));
    t.check("Color equality", sample == Color(240, 30, 1), true);
    t.check("Color inequality", sample != Color(240, 30, 2), true);
    t.check("Color accepts uppercase hex", Color::fromHex("FF800A"), Color(255, 128, 10));
    t.checkThrows<std::invalid_argument>("Color rejects malformed hex",
                                        [] { Color::fromHex("00ffx1"); });
    t.checkThrows<std::out_of_range>("Color rejects fourth channel", [&] { sample[3]; });
    t.check("Luminance preserves gray", Color::gray(254).luminance(), 254);
    std::ostringstream colorText;
    colorText << sample;
    t.check("Color stream format", colorText.str(), std::string("rgb(240, 30, 1)"));

    t.checkNear("Box blur sums to 1", Kernel::boxBlur().sum(), 1.0);
    t.checkNear("Gaussian blur sums to 1", Kernel::gaussianBlur().sum(), 1.0);
    t.checkNear("Emboss sums to 1", Kernel::emboss().sum(), 1.0);
    Grid impulse(3, 3);
    impulse(1, 1) = Color::gray(144);
    FilterFactory::create({"gaussian", 0})->apply(impulse);
    t.check("Gaussian filters a hand-built grid",
            impulse, Grid(3, 3, {Color(), Color(), Color(),
                                  Color(), Color::gray(36), Color(),
                                  Color(), Color(), Color()}));

    Grid rectangle(2, 3, {Color::gray(1), Color::gray(2), Color::gray(3),
                          Color::gray(4), Color::gray(5), Color::gray(6)});
    FilterFactory::create({"rotate", 90})->apply(rectangle);
    t.check("Clockwise rotation of a rectangle",
            rectangle, Grid(3, 2, {Color::gray(4), Color::gray(1),
                                    Color::gray(5), Color::gray(2),
                                    Color::gray(6), Color::gray(3)}));
    t.check("Crisp preset expands in order", FilterFactory::create({"crisp", 0})->name(),
            std::string("crisp[gaussian -> sharpen -> brighten(12)]"));
    t.checkThrows<std::invalid_argument>("Factory rejects unknown preset",
                                        [] { FilterFactory::create({"unknown", 0}); });
    
}

void extraCredit(TestReport& t) {
    t.check("HSL red", Color::fromHSL(0, 1, 0.5), Color(255, 0, 0));
    t.check("HSL green", Color::fromHSL(120, 1, 0.5), Color(0, 255, 0));
    t.check("HSL neutral gray", Color::fromHSL(0, 0, 0.5), Color(128, 128, 128));
    t.check("HSL wraps negative hue", Color::fromHSL(-120, 1, 0.5), Color(0, 0, 255));
    t.checkThrows<std::invalid_argument>("HSL rejects saturation above 1",
                                        [] { Color::fromHSL(0, 1.1, 0.5); });

    const Matrix<int> source(2, 2, {1, 2, 3, 4});
    const auto mapped = source.map([](int value) { return value / 2.0; });
    t.check("Matrix map changes element type", mapped, Matrix<double>(2, 2, {0.5, 1.0, 1.5, 2.0}));
    t.check("Matrix map leaves original alone", source.at(0, 0), 1);
    const auto empty = Matrix<int>(0, 3).map([](int value) { return std::to_string(value); });
    t.check("Matrix map preserves empty shape", empty.cols(), 3);

    const auto gaussian = Kernel::gaussianBlur5();
    t.check("Wide Gaussian has size 5", gaussian.size(), 5);
    t.checkNear("Wide Gaussian sums to 1", gaussian.sum(), 1.0);
    Grid pixels(5, 5);
    pixels.at(2, 2) = Color::gray(128);
    Grid expected(5, 5);
    expected.at(2, 2) = Color::gray(18);
    FilterFactory::create({"wideBlur", 0})->apply(pixels);
    t.check("5x5 Gaussian convolution changes center and preserves border", pixels, expected);
}

}  // namespace

bool runAllTests() {
    TestReport t;
    provided(t);
    yours(t);
    extraCredit(t);
    return t.summary();
}
