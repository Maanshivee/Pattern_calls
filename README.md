# PatternProject

A C++ project demonstrating reading initial tuples from a user defined/default file. Then it adds few other tuples with dummy data. Checks that various query interfaces work correctly and writes all the tuples back to a different user defined/default file.

The project includes:

- In-memory data structure  
- File read/write  
- Basic query operations  
- Unit tests (using assert)  
- clang build system  

# Requirements 
- g++ / clang++ (C++17)
- macOS, Linux, or Windows


# Features
- Add pattern call tuples consisting of an identifier, name, file path, and call flag.
- Retrieve pattern calls by identifier, name, or file path.
- List all pattern calls with specific attributes (e.g., skipped, not skipped).
- Store pattern call tuples to a file and read pattern calls from a file.
- Demo program to showcase the implemented functionalities.

# Usage

Follow the instructions provided by the demo program to interact with the pattern manager application and test its functionalities.

How to Build and Test
Clone the Repository:
 git clone https://github.com/Maanshivee/Pattern_calls.git

Build the Project:
Use Visual studio IDE to build the project by running the following command:
clang++ -std=c++17 -Iinc src/*.cpp -o build/pattern_app

Run the program from the command line by the following command:
./build/pattern_app

Run Tests:
After a successful build, you can run the unit tests using the following command:
clang++ -std=c++17 -Iinc tests/test_patterns.cpp src/Pat
ternStore.cpp src/SearchUI.cpp -o build/pattern_tests

Run the program from the command line by the following command:
./build/pattern_tests

This will execute all the unit tests and display the results. It also creates test_input.txt and test_output.txt files for testing purposes

# Questions

1) What are the benefits of your design?
    - Simple, readable code
    - Uses STL containers (map, unordered_multimap, vector, string) — no custom containers
    - Easy to extend (e.g., add filtering, sorting, additional indexes)
    - Efficient lookups: indexed by id (O(log n)), by name/path (O(k) where k = matches)
    - File I/O is straightforward and human-readable (sorted by id)
    - PatternStore abstracts data handling; SearchUI abstracts user interaction
    - Deterministic output: std::map ensures sorted order by id when saving to file

2) Do you see improvement potential? 
    Yes:

    Potential future improvements:
    - Use CSV/JSON instead of plain text files for better data robustness
    - Add validation for duplicate ids, invalid input values
    - Add better error handling and validation
    - Improve unit tests

3) What assumptions did you make and what trade-offs did you consider? 

   Assumptions:
    - Data fits in memory
    - File format is simple
    - Tuples do not change after initialization 
    
    Trade-offs:
    - Avoided advanced patterns
    - Text file format is easy, but less robust

4) What is the complexity (Big-O) of the queries? 
    - getById: O(log n) — binary search in std::map
    - getByName: O(k + log n) — hash lookup in nameIndex plus k pattern retrievals (k = matches)
    - getByPath: O(k + log n) — hash lookup in pathIndex plus k pattern retrievals
    - getSkipped: O(n) — requires full iteration to filter by called status
    - getCalled: O(n) — requires full iteration to filter by called status

7) Which part took the most time and why? 

   Designing the structure of the PatternStore class and SearchUI interface took the most time because I had to think about how to organize data, how to support file read and write, different user inputs and how to keep the code clean and simple without complicating it. The coding itself was straightforward once the structure was clear.
