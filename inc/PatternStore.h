#pragma once

#include "PatternCall.h"
#include <vector>
#include <string>

/**
 * Stores a collection of PatternCall objects and provides query functions.
 */
class PatternStore {
private:
    std::vector<PatternCall> patterns;

public:
    // Returns true if the file was successfully opened and parsed, false otherwise.
    bool loadFromFile(const std::string& filePath);
    // Returns true if the file was successfully written, false otherwise.
    bool saveToFile(const std::string& filePath) const;

    void addPattern(const PatternCall& p);

    const PatternCall* getById(int id) const;
    std::vector<PatternCall> getByName(const std::string& name) const;
    std::vector<PatternCall> getByPath(const std::string& path) const;
    std::vector<PatternCall> getSkipped() const;
    std::vector<PatternCall> getCalled() const;
};
