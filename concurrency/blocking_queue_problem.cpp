// blocking_queue_problem.cpp  —  a thread-safe, fixed-capacity buffer with shutdown.
//
// Several producer threads and several consumer threads hand std::string items
// through one BoundedBuffer. Implement its three operations:
//
//   put(item)   blocks while the buffer is FULL, then stores one item.
//   take(out)   blocks while the buffer is EMPTY, then removes one item into
//               `out` and returns true. Once the buffer is stopped AND empty it
//               returns false, so a consumer can finish cleanly.
//   stop()      stops accepting work and wakes every blocked thread.
//
// The driver runs 4 producers and 3 consumers, then calls stop() and joins
// everyone. It checks that no item is lost or duplicated and that the program
// actually terminates — a lost wake-up would hang the join.
//
// Fill in the three TODOs. Do not change the driver.
//
// Build:  g++ -std=c++17 -Wall -pthread blocking_queue_problem.cpp -o blocking_queue
// Run:    ./blocking_queue
#include <iostream>
#include <string>
#include <queue>
#include <set>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>

class BoundedBuffer {
public:
    explicit BoundedBuffer(std::size_t capacity) : capacity_(capacity) {}

    void put(const std::string& item) {
        std::unique_lock<std::mutex> lock(mu_);
        // TODO: wait until there is room (or we have been stopped). If stopped,
        //       just return. Otherwise store `item` and wake a waiting consumer.
    }

    bool take(std::string& out) {
        std::unique_lock<std::mutex> lock(mu_);
        // TODO: wait until an item is available (or we have been stopped). If the
        //       buffer is empty and stopped, return false. Otherwise move the
        //       front item into `out`, wake a waiting producer, and return true.
        return false;
    }

    void stop() {
        // TODO: mark the buffer stopped and wake everyone waiting in put()/take().
    }

private:
    std::size_t             capacity_;
    std::queue<std::string> q_;
    bool                    stopped_ = false;
    std::mutex              mu_;
    std::condition_variable not_full_;
    std::condition_variable not_empty_;
};

// ---- driver: do not change ----
int main() {
    const int P = 4, C = 3, N = 5000;     // 4 producers, 3 consumers, 5000 items each
    BoundedBuffer buf(16);

    std::atomic<long> produced{0}, consumed{0};
    std::mutex seen_mu;
    std::set<std::string> seen;

    std::vector<std::thread> prod, cons;
    for (int p = 0; p < P; ++p)
        prod.emplace_back([&, p] {
            for (int i = 0; i < N; ++i) {
                buf.put("p" + std::to_string(p) + "#" + std::to_string(i));
                ++produced;
            }
        });
    for (int c = 0; c < C; ++c)
        cons.emplace_back([&] {
            std::string s;
            while (buf.take(s)) {
                { std::lock_guard<std::mutex> lk(seen_mu); seen.insert(s); }
                ++consumed;
            }
        });

    for (auto& t : prod) t.join();   // every item has been produced
    buf.stop();                      // tell consumers to drain and finish
    for (auto& t : cons) t.join();   // must return — a lost wake-up hangs here

    long want = (long)P * N;
    bool ok = (produced == want) && (consumed == want) &&
              ((long)seen.size() == want);   // size == want means none lost, none duplicated

    std::cout << "produced=" << produced << " consumed=" << consumed
              << " distinct=" << seen.size() << " expected=" << want << "\n";
    std::cout << (ok ? "PASS" : "FAIL") << "\n";
    return ok ? 0 : 1;
}
