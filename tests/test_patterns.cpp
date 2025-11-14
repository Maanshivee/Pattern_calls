#include "PatternStore.h"
#include "SearchUI.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <climits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <tuple>

void prepareTestFile() {
    std::ofstream out("test_input.txt");
    out << "1 test1 src/test1.pat 1\n";
    out << "2 test2 src/test2.pat 0\n";
    out << "3 test3 src/test3.pat 1\n";
    out << "4 test4 src/test4.pat 0\n";
    out.close();
}

void test_load_from_file() {
    prepareTestFile();

    PatternStore store;
    bool ok = store.loadFromFile("test_input.txt");
    assert(ok == true);

    // File should load 4 entries
    auto p = store.getById(1);
    assert(p != nullptr);
    assert(p->name == "test1");

    assert(store.getById(100) == nullptr); // Nonexistent ID
}

void test_add_pattern() {
    PatternStore store;
    store.addPattern({10, "test5", "path/test5.pat", true});
    store.addPattern({11, "test6", "path/test6.pat", false});

    assert(store.getById(10) != nullptr);
    assert(store.getById(11)->called == false);
}

void test_search_id() {
    PatternStore store;
    store.addPattern({1, "Test7", "src/test7.pat", true});

    const PatternCall* p = store.getById(1);
    assert(p != nullptr);
    assert(p->name == "Test7");

    assert(store.getById(999) == nullptr); // Boundary: ID not found
}

void test_search_name() {
    PatternStore store;
    store.addPattern({1, "test8", "p1", true});
    store.addPattern({2, "test9", "p2", false});
    store.addPattern({3, "test10", "p3", true});

    auto v = store.getByName("test9");
    assert(v.size() == 1);

    auto empty = store.getByName("Unknown");
    assert(empty.size() == 0); // Boundary condition
}

void test_search_path() {
    PatternStore store;
    store.addPattern({1, "test10", "src/A.pat", true});
    store.addPattern({2, "test11", "src/B.pat", false});
    store.addPattern({3, "test12", "src/A.pat", true});

    auto list1 = store.getByPath("src/A.pat");
    assert(list1.size() == 2);

    auto list2 = store.getByPath("non/existent.pat");
    assert(list2.size() == 0); // Negative case
}

void test_search_skipped_and_called() {
    PatternStore store;
    store.addPattern({1, "test13", "src/A.pat", true});
    store.addPattern({2, "test14", "src/B.pat", false});
    store.addPattern({3, "test15", "src/C.pat", false});

    auto called = store.getCalled();
    auto skipped = store.getSkipped();

    assert(called.size() == 1);
    assert(skipped.size() == 2);
}

void test_save_to_file() {
    PatternStore store;
    store.addPattern({1, "SaveTest1", "path/test1.pat", true});
    store.addPattern({2, "SaveTest2", "path/test2.pat", false});

    bool ok = store.saveToFile("test_output.txt");
    assert(ok == true);

    std::ifstream in("test_output.txt");
    assert(in.is_open());

    int id;
    std::string name, path;
    bool flag;
    
    // Read all entries and verify them (order may vary)
    std::unordered_map<int, std::tuple<std::string, std::string, bool>> read_data;
    while (in >> id >> name >> path >> flag) {
        read_data[id] = std::make_tuple(name, path, flag);
    }

    // Verify entry 1
    assert(read_data.count(1) > 0);
    assert(std::get<0>(read_data[1]) == "SaveTest1");
    assert(std::get<2>(read_data[1]) == true);

    // Verify entry 2
    assert(read_data.count(2) > 0);
    assert(std::get<0>(read_data[2]) == "SaveTest2");
    assert(std::get<2>(read_data[2]) == false);

    // Clean up the test output file
    std::remove("test_output.txt");
}

void test_empty_file_load() {
    std::ofstream out("empty.txt");
    out.close();

    PatternStore store;
    // The empty file should open successfully but contain no records.
    bool ok = store.loadFromFile("empty.txt");
    assert(ok == true);

    assert(store.getById(1) == nullptr); // Nothing loaded

    // Clean up the temporary file created for this test.
    std::remove("empty.txt");
}

void test_invalid_file() {
    PatternStore store;
    // Should not crash; now loadFromFile returns false on failure so assert that.
    bool ok = store.loadFromFile("nonexistent.txt");
    assert(ok == false);

    assert(store.getById(0) == nullptr);
}

void test_boundary_values() {
    PatternStore store;

    store.addPattern({0, "Zero", "path/zero.pat", true});
    store.addPattern({INT_MAX, "Max", "path/max.pat", false});
    store.addPattern({INT_MIN, "Min", "path/min.pat", true});

    assert(store.getById(0) != nullptr);
    assert(store.getById(INT_MAX) != nullptr);
    assert(store.getById(INT_MIN) != nullptr);
}

void test_search_by_name_and_exit() {
    PatternStore store;
    store.addPattern({1, "someName", "path/one.pat", true});
    store.addPattern({2, "other", "path/two.pat", false});
    std::istringstream in("2\nsomeName\n6\n");
    std::ostringstream out;
    interactiveSearch(store, in, out);
    std::string s = out.str();
    
    assert(s.find("Found 1 pattern(s) with name 'someName'") != std::string::npos ||
           s.find("Found 1 pattern(s) with name \"someName\"") != std::string::npos ||
           s.find("Found 1 pattern(s) with name 'someName':") != std::string::npos);
}

void test_invalid_choice_then_exit() {
    PatternStore store;
    store.addPattern({1, "A", "p1", true});
    std::istringstream in("invalid\n6\n");
    std::ostringstream out;
    interactiveSearch(store, in, out);
    std::string s = out.str();
    assert(s.find("Invalid input; please enter a number between 1 and 6.") != std::string::npos ||
           s.find("Invalid choice.") != std::string::npos);
}

int main() {
    test_load_from_file();
    test_add_pattern();
    test_search_id();
    test_search_name();
    test_search_path();
    test_search_skipped_and_called();
    test_save_to_file();
    test_empty_file_load();
    test_invalid_file();
    test_boundary_values();

    // Search UI tests
    test_search_by_name_and_exit();
    test_invalid_choice_then_exit();

    std::cout << "All unit tests passed successfully" << std::endl;
    return 0;
}

