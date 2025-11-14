#include "PatternStore.h"
#include <fstream>
#include <sstream>
#include <iostream>

/* To load the input pattern file */
bool PatternStore::loadFromFile(const std::string& filePath) {
    patternId.clear();
    nameIndex.clear();
    pathIndex.clear();
    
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

        // Store in map by id
        patternId[p.id] = p;
        
        // Maintain secondary indexes
        nameIndex.insert({p.name, p.id});
        pathIndex.insert({p.patternFile, p.id});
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

    for (const auto& [id, p] : patternId) {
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
    patternId[p.id] = p;
    
    // Maintain indexes
    nameIndex.insert({p.name, p.id});
    pathIndex.insert({p.patternFile, p.id});
}

/* To look for the pattern by Id */
const PatternCall* PatternStore::getById(int id) const {
    auto it = patternId.find(id);
    if (it != patternId.end()) {
        return &it->second;
    }
    return nullptr;
}

/* To look for the pattern by Name */
std::vector<PatternCall> PatternStore::getByName(const std::string& name) const {
    std::vector<PatternCall> result;
    auto range = nameIndex.equal_range(name);
    for (auto it = range.first; it != range.second; ++it) {
        auto pit = patternId.find(it->second);
        if (pit != patternId.end()) {
            result.push_back(pit->second);
        }
    }
    return result;
}

/* To look for the pattern by Path */
std::vector<PatternCall> PatternStore::getByPath(const std::string& path) const {
    std::vector<PatternCall> result;
    auto range = pathIndex.equal_range(path);
    for (auto it = range.first; it != range.second; ++it) {
        auto pit = patternId.find(it->second);
        if (pit != patternId.end()) {
            result.push_back(pit->second);
        }
    }
    return result;
}

/* To look for the pattern by Skipped status */
std::vector<PatternCall> PatternStore::getSkipped() const {
    std::vector<PatternCall> result;
    for (const auto& [id, p] : patternId) {
        if (!p.called)
            result.push_back(p);
    }
    return result;
}

/* To look for the pattern by Called status */
std::vector<PatternCall> PatternStore::getCalled() const {
    std::vector<PatternCall> result;
    for (const auto& [id, p] : patternId) {
        if (p.called)
            result.push_back(p);
    }
    return result;
}
