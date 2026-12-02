// race_fix_problem.cpp  —  warm-up: fix a data race.
//
// Two threads each add 1 to `counter` 200,000 times. With no synchronization the
// final value is almost never 400,000: the read-modify-write of a shared variable
// races, and updates are lost.
//
// TODO: make the increment safe so the program prints 400000 every time.
//       Use a std::mutex and a std::lock_guard around the update.
//
// Build:  g++ -std=c++17 -Wall -pthread race_fix_problem.cpp -o race_fix
// Run:    ./race_fix
#include <iostream>
#include <thread>

const int PER_THREAD = 200000;
long counter = 0;

void work() {
    for (int i = 0; i < PER_THREAD; ++i) {
        // TODO: protect this update so no increment is lost.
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
