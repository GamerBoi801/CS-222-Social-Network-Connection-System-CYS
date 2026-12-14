#pragma once
// Tiny test harness: no external libraries needed.
#include <iostream>

static int g_passed = 0, g_failed = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (cond) { g_passed++; }                                                \
        else { g_failed++; std::cout << "  FAIL  " << __FILE__ << ":" << __LINE__ \
                                     << "  " #cond "\n"; }                       \
    } while (0)

#define TEST(name) static void name()
#define RUN(name)  do { std::cout << "- " #name "\n"; name(); } while (0)

inline int testSummary() {
    std::cout << "\n" << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
