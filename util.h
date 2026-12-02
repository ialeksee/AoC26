#pragma once

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

enum class DelimiterType {
    LineDelimited,
};

template <typename T>
std::vector<T> read_text_file(const std::string& file_path, DelimiterType delimiter) {
    std::ifstream input(file_path);
    if (!input) {
        throw std::runtime_error("Could not open input file: " + file_path);
    }

    std::vector<T> values;
    std::string line;

    switch (delimiter) {
    case DelimiterType::LineDelimited:
        while (std::getline(input, line)) {
            if (line.empty()) {
                continue;
            }

            std::istringstream parser(line);
            T value{};
            if (!(parser >> value)) {
                throw std::runtime_error("Could not parse line in input file: " + line);
            }

            parser >> std::ws;
            if (!parser.eof()) {
                throw std::runtime_error("Unexpected extra text in input line: " + line);
            }

            values.push_back(value);
        }
        break;
    }

    return values;
}

