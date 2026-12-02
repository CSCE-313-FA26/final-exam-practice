// blocking_queue_solution.cpp  —  reference solution.
//
// The pattern: one mutex, two condition variables (room to put, item to take),
// and a `stopped_` flag that appears in BOTH wait predicates so that stop() can
// wake every blocked thread. notify_all on shutdown; consumers drain what is
// left, then see "stopped and empty" and return false.
//
// Build:  g++ -std=c++17 -Wall -Wextra -pthread blocking_queue_solution.cpp -o blocking_queue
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
        not_full_.wait(lock, [this] { return q_.size() < capacity_ || stopped_; });
        if (stopped_) return;                 // stopped while we waited: drop it
        q_.push(item);
        lock.unlock();
        not_empty_.notify_one();
    }

    bool take(std::string& out) {
        std::unique_lock<std::mutex> lock(mu_);
        not_empty_.wait(lock, [this] { return !q_.empty() || stopped_; });
        if (q_.empty()) return false;         // stopped and fully drained
        out = std::move(q_.front());
        q_.pop();
        lock.unlock();
        not_full_.notify_one();
        return true;
    }

    void stop() {
        { std::lock_guard<std::mutex> lock(mu_); stopped_ = true; }
        not_empty_.notify_all();
        not_full_.notify_all();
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
