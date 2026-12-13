#include "Pipeline.h"

#include <iostream>
#include <utility>

void Pipeline::add(std::unique_ptr<Filter> filter) {
    if (filter) {
        filters_.push_back(std::move(filter));
    }
}

void Pipeline::run(Grid& pixels) const {
    for (const auto& filter : filters_) {
        filter->apply(pixels);
    }
}

void Pipeline::printSteps() const {
    std::cout << "FILTERS : ";
    if (filters_.empty()) {
        std::cout << "(none)\n";
        return;
    }
    const char* separator = "";
    for (const auto& filter : filters_) {
        std::cout << separator << filter->name();
        separator = " -> ";
    }
    std::cout << '\n';
}

int Pipeline::size() const {
    return static_cast<int>(filters_.size());
}
