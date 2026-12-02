// reassemble_problem.cpp  —  the byte-stream problem, without any sockets.
//
// A sender puts messages on a TCP-like stream. Each message is framed as:
//
//     [4-byte big-endian length][that many payload bytes]
//
// The stream arrives in arbitrary chunks that do NOT line up with message
// boundaries: a chunk may hold half a message, or two and a half messages.
// This is exactly why "one recv() == one message" is false for TCP.
//
// Implement Framer::feed(chunk): append the bytes, then return every COMPLETE
// message that can now be decoded, in order. Keep any trailing partial bytes for
// the next call.
//
// The driver frames three messages, then delivers the stream ONE BYTE AT A TIME
// (the meanest possible split) and checks the messages come back intact.
//
// Fill in the TODO. Do not change the driver.
//
// Build:  g++ -std=c++17 -Wall reassemble_problem.cpp -o reassemble
// Run:    ./reassemble
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>

class Framer {
public:
    // Append `chunk`, then return every complete message now available, in order.
    std::vector<std::string> feed(const std::string& chunk) {
        buf_ += chunk;
        std::vector<std::string> out;
        // TODO: while the buffer holds a 4-byte length followed by that many
        //       payload bytes, pull one message into `out` and erase those bytes
        //       from the buffer. Stop when only a partial message remains.
        //       The length is 4 bytes, big-endian (most significant byte first).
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
