// FilterFactory.cpp — P03 filters and kernel filters are registered for
// you. YOU write preset() and register the presets (README Part 5).

#include "FilterFactory.h"

#include "Brighten.h"
#include "FlipH.h"
#include "FlipV.h"
#include "Grayscale.h"
#include "Invert.h"
#include "Kernel.h"
#include "KernelFilter.h"
#include "Pipeline.h"
#include "Rotate.h"

#include <stdexcept>

namespace {

// Builds a Creator for a kernel filter.
FilterFactory::Creator kernel(Kernel (*makeKernel)(), const std::string& label) {
    return [makeKernel, label](const Operation&) {
        return std::make_unique<KernelFilter>(makeKernel(), label);
    };
}

// Builds a Creator for a preset: a Pipeline (Composite) made of other
// registered filters. The steps are created through the factory itself
// when the preset is used, so a preset can contain any filter, even
// another preset.
FilterFactory::Creator preset(const std::string& label, std::vector<Operation> steps) {
    return [label, steps](const Operation&) {
        auto pipeline = std::make_unique<Pipeline>(label);
        for (const auto& step : steps) {
            pipeline->add(FilterFactory::create(step));
        }
        return pipeline;
    };
}

}  // namespace

const std::map<std::string, FilterFactory::Creator>& FilterFactory::registry() {
    static const std::map<std::string, Creator> table = {
        // P03 filters
        {"brighten",  [](const Operation& op) { return std::make_unique<Brighten>(op.value); }},
        {"flipH",     [](const Operation&) { return std::make_unique<FlipH>(); }},
        {"flipV",     [](const Operation&) { return std::make_unique<FlipV>(); }},
        {"grayscale", [](const Operation&) { return std::make_unique<Grayscale>(); }},
        {"invert",    [](const Operation&) { return std::make_unique<Invert>(); }},
        {"rotate",    [](const Operation& op) { return std::make_unique<Rotate>(op.value); }},

        // Kernel filters (Adapter)
        {"blur",       kernel(&Kernel::boxBlur, "blur")},
        {"gaussian",   kernel(&Kernel::gaussianBlur, "gaussian")},
        {"wideBlur",   kernel(&Kernel::gaussianBlur5, "wideBlur")},
        {"sharpen",    kernel(&Kernel::sharpen, "sharpen")},
        {"edgeDetect", kernel(&Kernel::edgeDetect, "edgeDetect")},
        {"emboss",     kernel(&Kernel::emboss, "emboss")},

        // Presets (Composite)
        {"sketch", preset("sketch", {{"grayscale", 0}, {"edgeDetect", 0}, {"invert", 0}})},
        {"soft", preset("soft", {{"gaussian", 0}, {"gaussian", 0}, {"brighten", 15}})},
        {"crisp", preset("crisp", {{"gaussian", 0}, {"sharpen", 0}, {"brighten", 12}})},
    };
    return table;
}

std::unique_ptr<Filter> FilterFactory::create(const Operation& op) {
    const auto& table = registry();
    auto it = table.find(op.name);
    if (it == table.end())
        throw std::invalid_argument("no filter named '" + op.name + "'");
    return it->second(op);
}

std::vector<std::string> FilterFactory::names() {
    std::vector<std::string> result;
    for (const auto& entry : registry())
        result.push_back(entry.first);
    return result;
}
