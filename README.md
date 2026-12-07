# vexspoke

Preserved C23 CPU computation and behavior library snapshot for Vexgraph: math, algorithms, lockless concurrency, containers, reflection, reactive bindings, networking, search, regex, and the fixed-timestep engine loop.

> **Repository Split:** Active **vex lang (`.vex` v1.2)** development lives in [`vex-programming-language/core`](https://github.com/vex-programming-language/core) and [`vex-programming-language/vex`](https://github.com/vex-programming-language/vex). This repository (`vex-lib/vexspoke`) preserves the original C23 codebase and contains no `.vex` sources.

| Repository | Role | Source Language |
| :--- | :--- | :--- |
| **[`vex-lib/vexspoke`](https://github.com/vex-lib/vexspoke)** (this repo) | Preserved C23 computation and behavior library snapshot (`27` dirs + `vexspoke.h`) | C23 |
| **[`vex-programming-language/core`](https://github.com/vex-programming-language/core)** | Active native `.vex` v1.2 stdlib + 21 platform modules (`c23/` & `generic/` retired) | `.vex` + C23/ObjC shims |
| **[`vex-programming-language/vex`](https://github.com/vex-programming-language/vex)** | Compiler (`vexc`), C23 runtime, specs, corpus, editor bundle & LSP | C23, `.vex` fixtures, Python |

```bash
./tools/b build vexspoke
./tools/b run vexspoke
python3 tests/vexspoke/regex/run.py
```

## About

`vexspoke` provides the CPU-side computation and behavior layer for the Vexgraph stack. Its cooperating R2 storage owner is [Relational Engine (`re`)](https://github.com/vex-lib/relational-engine), which owns the allocator, `MemoryArena`, `BitPool`, `type/type.h` type algebra, and all `io/*` / `nio/*` implementations. `vexspoke` keeps no copies of `src/io` or `src/nio`, and depends on no R1/R3/R4/R5 headers.

The codebase follows strict C23 (`-std=gnu23`, `-Wall -Wextra -Werror`, `-mcpu=apple-m1`), avoids `->` arrow sugar in favor of `(*ptr).field`, and enforces a two-layer access cap (hoist intermediates into locals rather than chaining dereferences).

## Features

- **Math (`math/`, `lang/`)**: Zero-allocation `FastMath`, `Vec2`, `Vec3`, `Vec4`, and `Mat4`.
- **Collections (`struct/`)**: `List`, `Map`, `Queue`, `Deque`, `Stack`, `Set`, `MinHeap`, and `SparseSet`.
- **Concurrency (`thread/`)**: Lockless MPMC `RingBuffer` and C23 `stdatomic` ticket `SpinLock` with bounded backoff.
- **Reflection (`reflection/`, `oop/`)**: `Variable`, `Field` (with physical layout), `Struct`, `Class`, `Method`, class-to-byte-width table (`oop/stride.h`), and the vexspoke class registry built on `re/type/type.h`.
- **Networking (`net/`)**: Zero-allocation URL parser, JSON serializer, HTTP client, TLS streaming interface, and RFC 6455 `WebSocket` (`ws://`) client.
- **Search and Regex (`search/`, `regex/`)**: `Find` (substring, whole-word, SQL `LIKE`), `Calc` expression evaluator, `Spotlight` ranking, and a linear-time Pike-VM byte `Regex` engine (`Regex`, `RegexParser`, `RegexNodeList`, `RegexProgram`, `RegexVm`, `RegexCharClass`, `RegexSpan`).
- **Engine loop and platform bridges (`engine/`, `c23/`, `generic/`)**: Fixed-timestep `Loop`, macOS TouchID/SecureTransport/CoreAudio bridges, zero-cost `;;` annotation markers, and preprocessor arity constructor dispatch (`c23/constructor.h`).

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
