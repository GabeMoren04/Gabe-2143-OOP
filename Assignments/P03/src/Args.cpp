#include "Args.h"
#include "Console.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <iterator>
#include <stdexcept>

namespace {
[[noreturn]] void fail(const std::string& message) {
    printError(message);
    printUsage();
    std::exit(1);
}

bool isImageFile(const std::string& filename) {
    auto extension = std::filesystem::path(filename).extension().string();
    std::transform(extension.begin(), extension.end(), extension.begin(),
                   [](unsigned char ch) { return std::tolower(ch); });
    return extension == ".png" || extension == ".jpg" ||
           extension == ".jpeg" || extension == ".bmp";
}

bool looksLikeOption(const std::string& token) {
    return token.size() > 1 && token.front() == '-' &&
           !std::isdigit(static_cast<unsigned char>(token[1]));
}

int parseInteger(const std::string& flag, const std::string& value) {
    const std::string error = "invalid integer for '" + flag + "': '" + value + "'";
    std::size_t used = 0;
    try {
        const int number = std::stoi(value, &used);
        if (used == value.size()) {
            return number;
        }
    } catch (const std::invalid_argument&) {
        fail(error);
    } catch (const std::out_of_range&) {
        fail(error);
    }
    fail(error);
}

struct Option {
    const char* longName;
    const char* shortName;
    const char* operation;
    bool takesValue;
};

constexpr Option options[] = {
    {"--grayscale", "-g", "grayscale", false},
    {"--blur", "-l", "blur", false},
    {"--flipH", "-h", "flipH", false},
    {"--flipV", "-v", "flipV", false},
    {"--brighten", "-b", "brighten", true},
    {"--rotate", "-r", "rotate", true},
    {"--invert", "-i", "invert", false},
    {"--open", "", "", false},
};
} // namespace

Args Args::parse(int argc, char* argv[]) {
    if (argc < 2) {
        fail("input and output files are required");
    }
    if (argc < 3 || looksLikeOption(argv[2])) {
        fail("output file is required");
    }

    Args args;
    args.input = argv[1];
    args.output = argv[2];
    if (!isImageFile(args.input)) {
        fail("input must be an image file (.png, .jpg, .jpeg, .bmp): '" + args.input + "'");
    }
    if (!isImageFile(args.output)) {
        fail("output must be an image file (.png, .jpg, .jpeg, .bmp): '" + args.output + "'");
    }

    for (int i = 3; i < argc; ++i) {
        const std::string token = argv[i];
        const auto equals = token.find('=');
        const std::string flag = token.substr(0, equals);
        const auto option = std::find_if(std::begin(options), std::end(options),
                                         [&flag](const Option& candidate) {
            return flag == candidate.longName ||
                   (!flag.empty() && flag == candidate.shortName);
        });
        if (option == std::end(options)) {
            fail("unknown option '" + token + "'");
        }

        int value = 0;
        if (option->takesValue) {
            std::string valueText;
            if (equals != std::string::npos) {
                valueText = token.substr(equals + 1);
            } else if (i + 1 < argc) {
                valueText = argv[++i];
            }
            if (valueText.empty()) {
                fail("'" + flag + "' requires an integer value");
            }
            if (looksLikeOption(valueText)) {
                fail("'" + flag + "' expected a value but got option '" + valueText + "'");
            }
            value = parseInteger(flag, valueText);
            if (flag == "--brighten" || flag == "-b") {
                if (value < -255 || value > 255) {
                    fail("'" + flag + "' must be in [-255, 255]");
                }
            } else if (value != 0 && value != 90 && value != 180 && value != 270) {
                fail("'" + flag + "' must be one of {0, 90, 180, 270}");
            }
        } else if (equals != std::string::npos) {
            fail("'" + flag + "' does not take a value");
        }

        if (flag == "--open") {
            args.open = true;
        } else {
            // Retain repeat operations and their order for the filter pipeline.
            args.order.push_back({option->operation, value});
        }
    }
    return args;
}

void Args::print() const {
    std::cout << "INPUT   : " << input << '\n'
              << "OUTPUT  : " << output << '\n'
              << "ORDER   :";
    for (const Operation& operation : order) {
        std::cout << ' ' << operation.label();
    }
    std::cout << '\n';
}
