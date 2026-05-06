_This project has been created as part
of the 42 curriculum by razimmer._

### DESCRIPTION

Codexion is a concurrency simulation inspired by the classic Dining Philosophers
problem. A number of coders sit in a circle around a shared Quantum Compiler.
Between each pair of adjacent coders lies a USB dongle. To compile, a coder must
simultaneously hold two dongles. After compiling, they debug,
then refactor, then attempt to compile again. If a coder goes too long without
compiling, they burn out and the simulation ends.
The goal is to implement a correct, deadlock-free, starvation-free simulation using
POSIX threads and mutexes, with support for two dongle arbitration policies: FIFO
and EDF (Earliest Deadline First).

### INSTRUCTIONS

#### Compilation

```bash
cd coders
make
```
#### Usage

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All arguments are mandatory and must be positive integers (dongle_cooldown may
be 0). The scheduler must be exactly `fifo` or `edf`.

#### Examples

```bash
# 2 coders, 800ms burnout, 200ms per phase, 3 compiles required, no cooldown
./codexion 2 800 200 200 200 3 0 fifo

# 4 coders with EDF scheduling and 100ms dongle cooldown
./codexion 4 1000 200 200 200 5 100 edf
```

#### Cleanup

```bash
make fclean
```
#### Helgrind

When using Helgrind, you may encounter a false positive related to pthread_cond_timedwait.
This happens because glibc internally triggers a signal when the timeout expires. Helgrind detects this signal occurring without the lock being held, since it originates from within glibc itself.

To suppress this warning, run Helgrind with the provided suppression file:

valgrind --tool=helgrind --suppressions=helgrind.supp ./codexion ...

### RESOURCES

- https://en.wikipedia.org/wiki/Dining_philosophers_problem
- https://www.youtube.com/watch?v=FYUi-u7UWgw
- https://www.geeksforgeeks.org/c/multithreading-in-c/
- https://www.youtube.com/watch?v=zw8cNzX5ICc
- the peers <3

### BLOCKING CASES HANDELED

#### Deadlock Prevention
Deadlock requires four conditions to hold simultaneously (Coffman's conditions):
mutual exclusion, hold and wait, no preemption, and circular wait. We break
circular wait by enforcing a global dongle acquisition order: every coder always
acquires the lower-indexed dongle before the higher-indexed one. This is computed
in `get_dongles()` and eliminates the possibility of a circular dependency between
threads regardless of timing or cooldown state.

#### Starvation Prevention
Under FIFO scheduling, dongles are granted in arrival order, ensuring every waiting
coder eventually gets served. Under EDF scheduling, the coder with the earliest
burnout deadline is prioritised, which by definition prevents any coder from burning
out while another coder with a later deadline holds the resource. Both policies are
implemented via a per-dongle priority queue that is evaluated atomically under the
dongle's mutex.

#### Cooldown Handling
After a dongle is released it becomes unavailable for `dongle_cooldown` milliseconds.
Waiting threads use `pthread_cond_timedwait` with a short timeout (5ms) so they
wake themselves up when the cooldown expires even if no broadcast arrives. Without
this, a thread waiting purely on `pthread_cond_wait` would sleep indefinitely after
a cooldown-gated release.

#### Precise Burnout Detection
A dedicated monitor thread polls every 1ms and compares each coder's
`last_compile_start + time_to_burnout` against the current time. The 1ms polling
interval ensures the burnout log is printed within the required 10ms window. The
monitor sets `sim->stop` before logging so no further coder output can appear after
the burnout message.

#### Log Serialization
All output goes through `log_action()`, which holds `log_mutex` for the duration of
the `printf` call. This ensures no two log lines can interleave on stdout. The stop
flag is checked inside the same lock so coder threads cannot print after a burnout
has been declared.


### THREAD SYNCHRONIZATION MECHANISM

#### Mutexes used

| Mutex | Protects |
|---|---|
| `dongle->mutex` | dongle state: `in_use`, `available_at`, and the wait queue |
| `sim->log_mutex` | serializes all stdout output |
| `sim->sim_lock` | protects `sim->stop` for atomic read/write across threads |
| `coder->coder_lock` | protects `compile_count` increments |
| `coder->last_compile_lock` | protects `last_compile_start` updates read by monitor |

#### Condition variables
Each dongle has a `pthread_cond_t` used to wake waiting coders when the dongle
is released. `pthread_cond_broadcast` is called inside `release_dongle` while
holding the dongle mutex, waking all threads waiting on that dongle so they can
re-evaluate the queue. `pthread_cond_timedwait` is used instead of
`pthread_cond_wait` to handle the cooldown case where no broadcast will arrive
until a thread wakes itself.

#### Race condition prevention example
When coder thread A releases a dongle and coder thread B is waiting:
1. A locks `dongle->mutex`, sets `in_use = 0`, sets `available_at`, broadcasts, unlocks
2. B wakes from `timedwait` (still holding `dongle->mutex` on return)
3. B re-evaluates all conditions atomically under the mutex
4. If cooldown has not elapsed, B goes back to sleep — no busy-wait, no race

#### Monitor to coder communication
The monitor sets `sim->stop = 1` under `sim->sim_lock`, then calls
`wake_all_dongles()` which broadcasts on every dongle's condition variable. Coder
threads check `sim->stop` inside `wait_for_dongle` on each wakeup, and exit via
`pthread_exit` if set. Threads sleeping in `nap()` check `sim->stop` every 100
microseconds and return early if it is set.


### AI USAGE
AI was used throughout this project as a debugging and code review
assistant and to help with creating the README.
All code was written and understood by the
student. AI was used to accelerate debugging, not to generate full solutions.