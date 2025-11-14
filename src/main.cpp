#include <iostream>
#include "PatternStore.h"
#include "SearchUI.h"

int main() {
    PatternStore store;

    std::string inputFile;
    std::cout << "Enter the filename to fetch patterns from or press Enter to take the default file: ";
    std::getline(std::cin, inputFile);

    // If the user just pressed Enter, use the default filename
    if (inputFile.empty()) {
        inputFile = "patterns_input.txt";
        std::cout << "Using default file '" << inputFile << "'..." << std::endl;
    }
    
    // Try to load the user-specified file
    if (!store.loadFromFile(inputFile)) {
        std::cout << "File '" << inputFile << "' not found: press Enter to take the default file or type another filename: ";
        std::string retry;
        std::getline(std::cin, retry);
        
        if (retry.empty()) {
            // User pressed Enter: try the default file name
            if (store.loadFromFile("patterns_input.txt")) {
                std::cout << "Loaded default file 'patterns_input.txt'." << std::endl;
            }
        } else {
            // User provided another filename; try loading it
            if (!store.loadFromFile(retry)) {
                store.loadFromFile("patterns_input.txt");
                std::cout << "File '" << retry << "' not found; continuing with default file patterns_input.txt" << std::endl;
            }
        }
    }
    
    std::cout << "...Adding dummy patterns to file..." << std::endl;
    store.addPattern({10, "dummy1", "src/pat/Dummy1.pat", false});
    store.addPattern({11, "dummy2", "src/pat/Dummy2.pat", true});
    store.addPattern({12, "dummy3", "src/pat/Dummy3.pat", false});
    
    // Interactive search menu to search patterns
    interactiveSearch(store);

    std::string outputFile;
    std::cout << "Enter the filename to save patterns to or press enter to save to default file patterns_output.txt: ";
    std::getline(std::cin, outputFile);
    
    if (outputFile.empty()) {
        outputFile = "patterns_output.txt";
    }
    
    if (!store.saveToFile(outputFile)) {
        std::cerr << "Failed to save patterns to file '" << outputFile << "'" << std::endl;
        return 1;
    }

    std::cout << "...Saved all patterns to a new file '" << outputFile << "'..." << std::endl;
    return 0;
}
