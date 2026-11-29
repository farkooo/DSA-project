#pragma once
#include <istream>
#include <string>
#include "InputData.h"

class InputLoader {
public:
    // Returns nullptr and fills error on failure; otherwise the caller owns the result.
    InputData* load(const std::string& filename, std::string& error) const;
    InputData* load(std::istream& input, std::string& error) const;

private:
    bool loadProductsAndEvents(std::istream& input, InputData& data,
        int& lineNumber, std::string& error) const;
    Event* readEvent(const std::string& text, int lineNumber, std::string& error) const;
};
