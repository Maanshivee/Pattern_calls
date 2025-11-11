#pragma once
#include <string>

/**
 * Represents a single pattern call entry.
 */
struct PatternCall {
    int id;
    std::string name;
    std::string patternFile;
    bool called;
};
