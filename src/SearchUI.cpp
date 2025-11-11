#include "SearchUI.h"
#include <iostream>
#include <limits>

void interactiveSearch(const PatternStore& store, std::istream& in, std::ostream& out) {
    bool continueSearching = true;

    while (continueSearching) {
        // Interactive search menu
        int searchChoice = 0;
        out << "\nChoose a search option:" << std::endl;
        out << "1. Search by ID" << std::endl;
        out << "2. Search by Name" << std::endl;
        out << "3. Search by Path" << std::endl;
        out << "4. Show all called patterns" << std::endl;
        out << "5. Show all skipped patterns" << std::endl;
        out << "6. Exit search" << std::endl;
        out << "Enter your choice (1-6): ";
        in >> searchChoice;
        if (!in) {
            // Non-numeric input : clear and discard the rest of the line, then prompt again
            in.clear();
            std::string _discard;
            std::getline(in, _discard);
            out << "Invalid input; please enter a number between 1 and 6." << std::endl;
            continue;
        }
        // Clear the rest of the line (newline)
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (searchChoice) {
            case 1: {
                // Search by ID
                int searchId;
                out << "Enter the ID to search for: ";
                in >> searchId;
                if (!in) {
                    in.clear();
                    std::string _discard;
                    std::getline(in, _discard);
                    out << "Invalid ID input; returning to menu." << std::endl;
                    break;
                }
                in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                auto p = store.getById(searchId);
                if (p) {
                    out << "Found ID " << searchId << ": " << p->name
                             << " (File: " << p->patternFile << ", Called: " << p->called << ")" << std::endl;
                } else {
                    out << "No pattern found with ID " << searchId << std::endl;
                }
                break;
            }

            case 2: {
                // Search by Name
                std::string searchName;
                out << "Enter the name to search for: ";
                std::getline(in, searchName);

                auto results = store.getByName(searchName);
                if (!results.empty()) {
                    out << "Found " << results.size() << " pattern(s) with name '" << searchName << "':" << std::endl;
                    for (const auto& p : results) {
                        out << "  - ID: " << p.id << ", File: " << p.patternFile
                                 << ", Called: " << p.called << std::endl;
                    }
                } else {
                    out << "No patterns found with name '" << searchName << "'" << std::endl;
                }
                break;
            }

            case 3: {
                // Search by Path
                std::string searchPath;
                out << "Enter the path to search for: ";
                std::getline(in, searchPath);

                auto results = store.getByPath(searchPath);
                if (!results.empty()) {
                    out << "Found " << results.size() << " pattern(s) with path '" << searchPath << "':" << std::endl;
                    for (const auto& p : results) {
                        out << "  - ID: " << p.id << ", Name: " << p.name
                                 << ", Called: " << p.called << std::endl;
                    }
                } else {
                    out << "No patterns found with path '" << searchPath << "'" << std::endl;
                }
                break;
            }

            case 4: {
                // Show all called patterns
                auto called = store.getCalled();
                out << "Called patterns: " << called.size() << std::endl;
                if (!called.empty()) {
                    for (const auto& p : called) {
                        out << "  - ID: " << p.id << ", Name: " << p.name
                                 << ", File: " << p.patternFile << std::endl;
                    }
                }
                break;
            }

            case 5: {
                // Show all skipped patterns
                auto skipped = store.getSkipped();
                out << "Skipped patterns: " << skipped.size() << std::endl;
                if (!skipped.empty()) {
                    for (const auto& p : skipped) {
                        out << "  - ID: " << p.id << ", Name: " << p.name
                                 << ", File: " << p.patternFile << std::endl;
                    }
                }
                break;
            }

            case 6: {
                // Exit search
                out << "Exiting search." << std::endl;
                continueSearching = false;
                break;
            }

            default:
                out << "Invalid choice. Please enter a number between 1 and 6." << std::endl;
                break;
        }
    }
}

