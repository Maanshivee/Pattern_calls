#pragma once

#include "PatternCall.h"
#include <map>
#include <string>
#include <unordered_map>

/**
 * Stores a collection of PatternCall objects and provides query functions.
 */
class PatternStore {
private:
    std::map<int, PatternCall> patternId;                       // id -> PatternCall
    std::unordered_multimap<std::string, int> nameIndex;        // name -> id
    std::unordered_multimap<std::string, int> pathIndex;        // path -> id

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
