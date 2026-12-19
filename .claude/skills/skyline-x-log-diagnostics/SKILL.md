---
name: skyline-x-log-diagnostics
description: "Take a ScarletNX log or crash report to its first failure, and give each later error its cause and file. Use it on a player's log, on a game that does not start, or to compare two logs."
---

# Log to the first failure

The goal is the first failure, not the last line. Most errors in a log are consequences of one earlier error. Give
that error its file and function. Then give each later error the earlier one that caused it.

Do not write a log line, a result or a test that did not occur. If the log does not show the cause, say so. Then list the
information that the log lacks.

## 1. Read the header

The runtime writes these lines first (src/nx/runtime/main.c, "ScarletNX - %s" on):

| Line | Meaning | Source |
| --- | --- | --- |
| `ScarletNX - <title>` | The program | main.c |
| `build: ...` | Branch, commit, compiler, system | snx_build_log_line, cmake/commit.cmake |
| `run: ...` | When and how it started | snx_run_log_line |
| `system: <OS>, <CPU>, <n> threads, <n> GB RAM` | The host | plat_system_info, plat_win32.c or plat_posix.c |
| `settings: ...` | The .ini values that differ from the default | options.c |
| `last start: ...` | How the last start ended, if it did not end with an exit | mark_start, main.c |

Then the log has the load of the module, the kernel, the services and the GPU. Note these values first:
- the commit,
- the OS and the CPU,
- the GPU and the driver (the line of vk/device.c, "vulkan: %s has Vulkan ...").

## 2. Summarize the log with the build

```bash
build/scarletnx --scan-log <id>.log --format markdown   # or json
```

It gives the build line, the system, the outcome (no failure logged, crash, svcBreak, thread stopped, host abort,
fatal) and the first fatal line. This tool reads the format of this runtime, so trust it before grep.

The logs are in these places:
- The game folder: `recompiled/<id>/<id>.log` in the data folder (`~/.local/share/scarletnx/` on Linux,
  `%APPDATA%` on Windows, or `SNX_RECOMPILED_DIR`).
- The recompile itself prints to the console of `scarletnx -r work/Game`. It does not write a game log.

## 3. Find the first failure

Read the log from the start of the failed operation, not from its end. These are the first failures, in the order
that they stop the start:

| What the log shows | Where it starts | What it means |
| --- | --- | --- |
| `FATAL: Cannot find the recompiled code` | main.c load_module | The program and its `<id>_code.dll` (or `.so`) are not together, or `--game=` names the wrong folder. |
| `FATAL: ... could not be loaded: <dlerror>` | plat_dl_open, plat_win32.c | The DLL or .so needs a library that is not there (FFmpeg, SDL3, Vulkan loader), or the DLL is from another architecture. |
| `FATAL: ... is not a ScarletNX game module` | main.c load_module | The file is not the module, or the copy of the module is not complete. |
| `FATAL: The recompiled code is from another ScarletNX version (SNX_ABI ...)` | main.c, cpu.h SNX_ABI | The runtime changed the ABI. Recompile the game. |
| `FATAL: Out of memory for the game's dispatch table` | main.c dispatch_init | The host has too little RAM for the code range. |
| `cpu: needs ..., this host has ...` | mach/native.c snx_native_lacks | The recompiled code needs an extension that this CPU has not (AVX2, for example). Recompile on this machine. |
| `vulkan: ... has Vulkan 1.2...` | vk/device.c | The driver is below Vulkan 1.3. Install the newest driver of the GPU vendor. |
| `*** Crash (signal 11|7) at host pc=...` | crash.c | A guest thread or the runtime touched a bad address. Continue with the `snx-crash` skill. |
| `*** The game called svcBreak (reason ...)` | crash.c | An assert of the SDK failed. Find the check in the caller (`snx-crash`). |
| `No new frame for N seconds` | main.c | The game's threads wait. Look for a lock (`snx-crash`, "a hang"). |
| `vulkan: VUID-...` | Vulkan validation layer | The runtime broke a Vulkan rule. Set `vk_validation=1` to see it. |

## 4. Separate the cause from the consequences

These errors are almost always consequences. Do not fix them first:
- A crash in a thread after a FATAL line in another thread.
- `vkDeviceLost` or `VK_ERROR_DEVICE_LOST` after a validation error or a driver crash.
- A `svcBreak` in `nn::os` or `nn::diag` after a service gave an answer that real hardware does not give.
- No frame, after a thread stopped.
- Black picture, after the renderer skips a draw or a shader fails.

## 5. Give the error its file

1. Name the function from the crash report (`#0`, `<name+off>`). Use `tools/symbols.py work/Game ADDR`.
2. Disassemble one function (`tools/disasm.py work/Game NAME`).
3. Find the runtime file that answers the call that gave the bad value (CLAUDE.md, "Where things are").
4. Read `git log -L :FUNCTION:FILE` and `git log --oneline -- FILE` for regressions.
5. If the fault is a GPU fault, read the driver's name in the log first. Do not use an NVIDIA workaround for an
   Intel driver (extension_bans.txt, src/common/gpu/vk/).

## 6. Write the report

Write one file in `diagnostics/reports/` for each log. Use the form of `diagnostics/reports/TEMPLATE.md`. Name the
file `YYYY-MM-DD-<short cause>.md`, for example `2026-12-19-cannot-find-code.md`. The report has these parts:
1. Summary.
2. Main error: the first failure, with its log line.
3. Sequence of events.
4. Cause, or hypotheses with a confidence.
5. Files involved.
6. Corrections.
7. Tests.
8. Result.
9. Items that stay open.

If the player sends a new log, compare it with the newest report first:
- The same first failure: the cause stays.
- A new first failure: the correction worked, and a new problem is there.
- No failure: name the scene that you ran, the time, and the number of runs.

## 7. What not to do

- Do not tune a delay, add a retry or add a case for one title ID (CLAUDE.md, "Find the mechanism").
- Do not turn off a check to make the game start.
- Do not copy a key, a dump or a title ID from the log into git. `tools/game_tag.py` gives a game its tag.
