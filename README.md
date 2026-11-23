# vexspoke

R2 CPU computation and behavior library for Vexgraph: math, algorithms, lockless concurrency, containers, reflection, reactive bindings, networking, search, regex, and the fixed-timestep engine loop.

```bash
./tools/b build vexspoke
./tools/b run vexspoke
python3 tests/vexspoke/regex/run.py
```

## About

`vexspoke` provides the CPU-side computation and behavior layer for the Vexgraph stack. Its cooperating R2 storage owner is [Relational Engine (`re`)](https://github.com/vex-lib/relational-engine), which owns the allocator, `MemoryArena`, `BitPool`, `type/type.h` type algebra, and all `io/*` / `nio/*` implementations. `vexspoke` keeps no copies of `src/io` or `src/nio`, and depends on no R1/R3/R4/R5 headers.

The codebase follows strict C23 (`-std=gnu23`, `-Wall -Wextra -Werror`, `-mcpu=apple-m1`), avoids `->` arrow sugar in favor of `(*ptr).field`, and enforces a two-layer access cap (hoist intermediates into locals rather than chaining dereferences).

## Features

- **Math (`src/lang`)**: Zero-allocation `FastMath`, `Vec2`, `Vec3`, `Vec4`, and `Mat4`.
- **Collections (`src/struct`)**: `List`, `Map`, `Queue`, `Deque`, `Stack`, `Set`, `MinHeap`, and `SparseSet`.
- **Concurrency (`src/atomic`)**: Lockless MPMC `RingBuffer` and C23 `stdatomic` ticket `SpinLock` with bounded backoff.
- **Reflection (`src/reflection`, `src/oop`)**: `Variable`, `Field` (with physical layout), `Struct`, `Class`, `Method`, class-to-byte-width table (`src/oop/stride.h`), and the vexspoke class registry built on `re/type/type.h`.
- **Networking (`src/net`)**: Zero-allocation URL parser, JSON serializer, HTTP client, TLS streaming interface, and RFC 6455 `WebSocket` (`ws://`) client.
- **Search and Regex (`src/search`, `src/regex`)**: `Find` (substring, whole-word, SQL `LIKE`), `Calc` expression evaluator, `Spotlight` ranking, and a linear-time Pike-VM byte `Regex` engine (`Regex`, `RegexParser`, `RegexNodeList`, `RegexProgram`, `RegexVm`, `RegexCharClass`, `RegexSpan`).
- **Engine loop and platform bridges (`src/engine`, `src/objc`, `src/annotation`, `src/c23`)**: Fixed-timestep `Loop`, macOS TouchID/SecureTransport/CoreAudio bridges, zero-cost `;;` annotation markers, and preprocessor arity constructor dispatch (`src/c23/constructor.h`).

## Build and test

From the `worktree/` root:

```bash
./tools/b build vexspoke
./tools/b run vexspoke                  # headless 4-producer ring harness
python3 tests/vexspoke/regex/run.py     # strict C23 + ASan/UBSan regex suite
./tools/shell/test.sh vexspoke
```

## Future

- Add a TLS backend behind `net/tls.h` to enable `wss://` WebSocket connections.
- Complete the staged migration of retained containers and `src/relational` bindings onto per-library `MemoryArena` and R2 storage.
- Expand `Regex` fault-injection, execution budgets, and cancellation coverage.

## Scope and Limitations

- **macOS arm64 only**: Owner tests and sanitizers are proven on Apple Silicon macOS; Windows is untested.
- **No storage, GPU, or UI ownership**: Memory/IO live in `re`, GPU dispatch in `graphvex`, window/reloading in `hotcwap`/`lifetime`, and UI in `darling`.
- **Regex v1 constraints**: Byte-oriented and greedy-only (no lazy/possessive quantifiers, lookaround, backreferences, `\b`, named groups, or Unicode classes). `RegexVm` allocates bounded scratch per match (cold path, not a frame path).
- **WebSocket TLS**: `wss://` is refused until a TLS backend lands behind `net/tls.h`.
