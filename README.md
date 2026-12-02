# Final Exam Practice — CSCE 313 (Fall 2026)

Practice problems, **with solutions**, for the post-midterm coding material. Each
problem is a short, self-contained program with a `TODO`; a reference solution
sits next to it so you can check your work.

> These are practice problems written to exercise the same **skills** the exam
> uses. They are **not** the exam problems.

## How to use this repo

1. Open a `*_problem` file and read the comment at the top — it is the full spec.
2. Fill in the `TODO`(s). Do not change the driver / test code below it.
3. Build and run it; it prints `PASS` / `FAIL` (C++) or the lines you must produce
   (Scapy). Compare against the matching `*_solution` file.
4. `make` builds and runs **every reference solution** so you can see the target
   output.

```
make            # build + run all solutions (C++ and Scapy)
make concurrency / make framing / make scapy
make sample     # regenerate scapy/sample.pcap
make clean      # remove built binaries and __pycache__
```

## What's here

### concurrency/ — threads, mutexes, condition variables
| Problem | Skill |
|---|---|
| `race_fix` | protect a shared counter with a mutex (warm-up) |
| `blocking_queue` | a thread-safe bounded buffer with **graceful shutdown**: two condition variables, a stop flag in both wait predicates, `notify_all`, drain |

### framing/ — the byte-stream problem
| Problem | Skill |
|---|---|
| `reassemble` | reassemble length-prefixed messages from a stream that arrives in arbitrary chunks — why "one `recv()` is one message" is false for TCP |

### scapy/ — offline packet analysis (no root)
| Problem | Skill |
|---|---|
| `syn_filter` | find TCP connection attempts (SYN set, ACK clear) and read `dport` (warm-up) |
| `dns_names` | extract DNS query names (warm-up) |
| `pcap_report` | read a capture once and print a labelled summary across IP / TCP / UDP / ICMP / ARP |

`scapy/sample.pcap` is a small, deterministic capture built offline by
`make_sample.py` — no live interface and no root needed, which is exactly how you
analyse a saved capture on the lab machines.

## Requirements

- `g++` with C++17 and `-pthread` (the lab machines have it).
- `python3` with Scapy (`import scapy` — already present on the lab machines; the
  programs only use Scapy's **offline** surface, so no root).

## Fundamentals — the topic practice repos

This repo is exam-style practice. For drills on each topic, work the public repos:

- **`threads-practice`** — mutexes, condition variables, semaphores, bounded buffer
- **`scapy-practice`** — building, inspecting and dissecting packets; reading pcaps
- **`crypto-practice`** — RSA encrypt/decrypt, sign/verify, hashing

## Exam logistics

See **<https://csce-313-fa26.github.io/final-exam-instructions/>** for the date,
window, rules and topics.
