#include "PatternStore.h"
#include <fstream>
#include <sstream>
#include <iostream>

/* To load the input pattern file */
bool PatternStore::loadFromFile(const std::string& filePath) {
    patterns.clear();
    std::ifstream in(filePath);

    if (!in.is_open()) {
        // Return false to indicate the file couldn't be opened.
        // so callers (and tests) can decide how to handle the failure.
        return false;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        PatternCall p;
        ss >> p.id >> p.name >> p.patternFile >> p.called;

        patterns.push_back(p);
    }

    return true;
}

/* To save the patterns to file */
bool PatternStore::saveToFile(const std::string& filePath) const {
    std::ofstream out(filePath);

    if (!out.is_open()) {
        std::cerr << "Could not write file: " << filePath << std::endl;
        return false;
    }

    for (const auto& p : patterns) {
        out << p.id << " "
            << p.name << " "
            << p.patternFile << " "
            << p.called << "\n";
    }

    // Ensure all data is flushed to disk
    out.close();
    return out.good();
}

/* To add the dummy patterns to file */
void PatternStore::addPattern(const PatternCall& p) {
    patterns.push_back(p);
}

/* To look for the pattern by Id */
const PatternCall* PatternStore::getById(int id) const {
    for (const auto& p : patterns) {
        if (p.id == id)
            return &p;
    }
    return nullptr;
}

/* To look for the pattern by Name */
std::vector<PatternCall> PatternStore::getByName(const std::string& name) const {
    std::vector<PatternCall> result;
    for (const auto& p : patterns) {
        if (p.name == name)
            result.push_back(p);
    }
    return result;
}

/* To look for the pattern by Path */
std::vector<PatternCall> PatternStore::getByPath(const std::string& path) const {
    std::vector<PatternCall> result;
    for (const auto& p : patterns) {
        if (p.patternFile == path)
            result.push_back(p);
    }
    return result;
}

/* To look for the pattern by Skipped status */
std::vector<PatternCall> PatternStore::getSkipped() const {
    std::vector<PatternCall> result;
    for (const auto& p : patterns) {
        if (!p.called)
            result.push_back(p);
    }
    return result;
}

/* To look for the pattern by Called status */
std::vector<PatternCall> PatternStore::getCalled() const {
    std::vector<PatternCall> result;
    for (const auto& p : patterns) {
        if (p.called)
            result.push_back(p);
    }
    return result;
}
