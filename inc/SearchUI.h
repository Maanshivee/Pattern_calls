#pragma once

#include "PatternStore.h"
#include <iostream>
#include <istream>
#include <ostream>

// Shows interactive search menu and performs searches on the provided PatternStore.
// Accepts input/output streams so it can be unit-tested. Defaults use std::cin/std::cout.
void interactiveSearch(const PatternStore& store, std::istream& in = std::cin, std::ostream& out = std::cout);
