# framing

The byte-stream problem, with no sockets in the way.

## reassemble (exam-style)

TCP is a stream of bytes, not a stream of messages — one `recv()` does not line up
with one `send()`. So a sender frames each message:

```
[4-byte big-endian length][that many payload bytes]
```

`reassemble_problem.cpp` — implement `Framer::feed(chunk)`: append the bytes, then
return every **complete** message now decodable, in order, keeping any trailing
partial bytes for the next call. The driver delivers the stream **one byte at a
time** (the meanest split) and checks the messages come back intact, including an
empty message.

The idea: keep a running buffer; while it holds a 4-byte length followed by that
many payload bytes, cut one message off the front and repeat; stop as soon as only
a partial message is left.

```
g++ -std=c++17 -Wall reassemble_problem.cpp -o reassemble && ./reassemble
```

Solution output:

```
recovered 3 of 3 messages
  [hello]
  []
  [a much longer third message!]
PASS
```

This is the core of Lab 6: you must frame messages and move exact byte counts
(`send_all` / `recv_all`) because the stream itself has no message boundaries.
