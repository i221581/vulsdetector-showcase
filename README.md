# VulsDetector Showcase

A tiny C/C++ repository with planted security bugs and a safe look-alike for live VulsDetector demonstrations.

| File | Planted issue | What VulsDetector shows |
| --- | --- | --- |
| `src/motd.c` | 47-byte string copied into a 16-byte buffer (CWE-120) | Flagged and **proven unsafe** (`violation-supported`) |
| `src/banner.c` | 9-byte string copied into a 32-byte buffer | Flagged, then **proven safe** (`bounded-safety-evidenced`), still listed |
| `src/greet.c` | `strcpy` of caller input into a 16-byte buffer (CWE-120) | Flagged, `unresolved`: the input length has no bound, so no proof either way |
| `src/logger.c` | User-controlled format string `printf(msg)` (CWE-134) | Flagged, `unresolved` |
| `src/config.c` | `malloc` result used without a `NULL` check (CWE-476) | Flagged, `unresolved` |
| `src/notes.c` | `memcpy` of an unbounded length into a 20-byte buffer behind an always-true guard; real bug from `file` 35c94dc6 (CWE-120) | Flagged (`cwe-119-memcpy-no-bounds` CWE-119, `cwe-125-memcpy-src-unbounded` CWE-125, and Cppcheck `incorrectLogicOperator` CWE-571 on the guard), all `unresolved`: the length has no bound, so no proof either way |
| `src/status.c` | 16-byte string copied into the 8-byte global `g_status`, declared in `include/state.h` (CWE-120) | Flagged and **proven unsafe** (`violation-supported`); the proof trail jumps to the header for the buffer size |
| `src/session.c` | A 140-line service with two planted overflows far from their declarations: 46 bytes into the 24-byte global `g_banner` (declared at line 15, written at line 135), and 34 bytes into a 16-byte `malloc` at the other end of `session_open()` (CWE-120) | Both flagged and **proven unsafe** (`violation-supported`); each proof trail jumps from the write back to the declaration or allocation |
| `src/shape.cpp` | `strcpy` in a C++ constructor | Flagged, `unresolved` (proofs are scoped to C) |
| `src/main.c` | Entry point | No finding |

The scan reports coverage as `incomplete` on a machine without system headers for Cppcheck or a Clang build setup; every finding is still listed.

## Run it locally

```sh
node D:/FYP/vulsdetector-extension/vulsdetector/dist/vulsdetector-ci.js --root . --json
```

## Use with Claude Code

`.mcp.json` connects the MCP server when this folder is opened.

## Pull request demo

1. Create a new branch from `main`.
2. Add a bug to a `src/` file and commit it.
3. Open a pull request to see the job summary and code-scanning annotations.
