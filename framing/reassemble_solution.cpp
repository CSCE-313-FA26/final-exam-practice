// reassemble_solution.cpp  —  reference solution.
//
// Keep a running buffer. As long as the buffer holds a full 4-byte length plus
// that many payload bytes, cut one message off the front and keep going. The
// moment only a partial message is left, stop and wait for the next feed().
//
// Build:  g++ -std=c++17 -Wall -Wextra reassemble_solution.cpp -o reassemble
// Run:    ./reassemble
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>

class Framer {
public:
    std::vector<std::string> feed(const std::string& chunk) {
        buf_ += chunk;
        std::vector<std::string> out;
        while (buf_.size() >= 4) {
            uint32_t n = ((uint32_t)(uint8_t)buf_[0] << 24)
                       | ((uint32_t)(uint8_t)buf_[1] << 16)
                       | ((uint32_t)(uint8_t)buf_[2] << 8)
                       |  (uint32_t)(uint8_t)buf_[3];
            if (buf_.size() < 4 + (std::size_t)n) break;   // message not complete yet
            out.push_back(buf_.substr(4, n));
            buf_.erase(0, 4 + n);
        }
        return out;
    }
private:
    std::string buf_;
};

// ---- driver: do not change ----
static std::string frame(const std::string& msg) {
    uint32_t n = (uint32_t)msg.size();
    std::string s;
    s.push_back((char)((n >> 24) & 0xFF));
    s.push_back((char)((n >> 16) & 0xFF));
    s.push_back((char)((n >> 8)  & 0xFF));
    s.push_back((char)( n        & 0xFF));
    s += msg;
    return s;
}

int main() {
    std::vector<std::string> msgs = {"hello", "", "a much longer third message!"};
    std::string stream;
    for (const auto& m : msgs) stream += frame(m);

    Framer f;
    std::vector<std::string> got;
    for (char c : stream)                      // deliver one byte at a time
        for (const auto& m : f.feed(std::string(1, c))) got.push_back(m);

    bool ok = (got == msgs);
    std::cout << "recovered " << got.size() << " of " << msgs.size() << " messages\n";
    for (const auto& m : got) std::cout << "  [" << m << "]\n";
    std::cout << (ok ? "PASS" : "FAIL") << "\n";
    return ok ? 0 : 1;
}
