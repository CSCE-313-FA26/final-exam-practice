# concurrency

Threads, mutexes and condition variables. Build each with `-pthread`.

## race_fix (warm-up)

`race_fix_problem.cpp` — two threads each add 1 to a shared counter 200,000 times.
Without synchronization the total is almost never 400,000. Protect the update with
a `std::mutex` + `std::lock_guard`.

```
g++ -std=c++17 -Wall -pthread race_fix_problem.cpp -o race_fix && ./race_fix
```

Solution output:

```
counter = 400000  (expected 400000)
PASS
```

## blocking_queue (exam-style)

`blocking_queue_problem.cpp` — implement a thread-safe, fixed-capacity buffer that
several producers and consumers share:

- `put(item)` blocks while **full**, then stores one item.
- `take(out)` blocks while **empty**; returns `false` once the buffer is stopped
  **and** drained, so a consumer can finish.
- `stop()` stops accepting work and wakes **every** blocked thread.

The driver runs 4 producers and 3 consumers, calls `stop()`, and joins everyone.
It checks that nothing is lost or duplicated and that the program terminates — a
lost wake-up would hang the join.

The whole trick:

- one mutex, **two** condition variables (room to put, item to take);
- a `stopped_` flag that appears in **both** wait predicates, so `stop()` can wake
  a thread that is asleep;
- `notify_all` on shutdown; consumers drain the rest, then see "stopped and empty"
  and return `false`.

```
g++ -std=c++17 -Wall -pthread blocking_queue_problem.cpp -o blocking_queue && ./blocking_queue
```

Solution output:

```
produced=20000 consumed=20000 distinct=20000 expected=20000
PASS
```

This is the pattern behind Lab 5's thread pool and the `week11/bounded_buffer`
lecture example. For more drills see the `threads-practice` repo.
