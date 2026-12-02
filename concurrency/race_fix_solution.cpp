// race_fix_solution.cpp  —  warm-up solution.
//
// A std::lock_guard locks the mutex on construction and unlocks it at the end of
// the loop body, so only one thread updates `counter` at a time.
//
// Build:  g++ -std=c++17 -Wall -Wextra -pthread race_fix_solution.cpp -o race_fix
// Run:    ./race_fix
#include <iostream>
#include <thread>
#include <mutex>

const int PER_THREAD = 200000;
long counter = 0;
std::mutex m;

void work() {
    for (int i = 0; i < PER_THREAD; ++i) {
        std::lock_guard<std::mutex> lock(m);   // locks here, unlocks at end of scope
        counter = counter + 1;
    }
}

int main() {
    std::thread a(work), b(work);
    a.join();
    b.join();

    long expected = 2L * PER_THREAD;
    std::cout << "counter = " << counter << "  (expected " << expected << ")\n";
    std::cout << (counter == expected ? "PASS" : "FAIL (race)") << "\n";
    return counter == expected ? 0 : 1;
}
