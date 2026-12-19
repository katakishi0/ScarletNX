# 2026-12-18 Vita homebrew aborts at address 0 after a thread is made

## Summary

A Vita homebrew game (VitaXMB 1.11.0, a homebrew title, not a commercial game) starts on Windows, loads its files,
makes a worker thread, then the main thread aborts at address 0. The main thread called `SceThreadmgr` NID
`0xBACA6891` (`_sceKernelGetThreadTLSAddr`) just before. ScarletNX had no handler for it, so the import returned 0,
and the game used that 0 as a pointer.

## Host (from the log header)

| Field | Value |
| --- | --- |
| Build | `ScarletNX main c205775, committed 2026-12-06 (clang 23.1.6, Windows x86_64)` |
| System | Positivo notebook, Intel Celeron N5100 (8 threads, no AVX2), 8 GB RAM, Windows 10 Pro Education 22H2 x86-64 (the player's report). The `system:` line is not in the run log. |
| GPU and driver | The N5100's UHD Graphics, `Intel(R) HD Graphics Gen11, driver Intel Corporation Intel driver, Vulkan 1.3`, from the run of 2026-12-18. The earlier nightly (`5172f62`, 2026-12-02) ended with a gpu-lost error on the same GPU. |

## Main error

```
vita: SceThreadmgr's 0xbaca6891 is not implemented (thread "main thread", lr 0x817ae92d)
  args r0-r3 40010101 00000089 0000009f 00100000; code before the call: ... 2089 f00d e9de 4607 683e ...
*** Host exception 0xc0000005 at host pc 00007FFDCA546F27, address 0000026803700000 (read)
*** Crash: data abort at 0x00000000 in thread "main thread" at pc 0x817ae92c (Thumb)
```

The thread list in the same report has `thread 0x40010101 "pthread": pc 0x00000000, not started`, so r0 is the
UID of the thread that the game had just made.

## Sequence of events

1. The runtime loads the module, opens the Vulkan device (Intel Gen11, Vulkan 1.3), and the game reads its assets.
2. The game calls `sceKernelCreateThread` for `pthread` (UID 0x40010101). This is a handler of the runtime.
3. The main thread calls `_sceKernelGetThreadTLSAddr(0x40010101, 0x89)` for that thread. No handler: the import stub
   gives 0.
4. The game does `mov r7, r0; ldr r6, [r7]` at 0x817ae92c. r7 is 0, so it reads address 0 and aborts.

## Cause

The import table of the Vita runtime (`src/vita/hle/kernel.hook`) had `sceKernelGetTLSAddr` (0xb295eb61, the
caller's own slot) but not `_sceKernelGetThreadTLSAddr` (0xBACA6891). The henkaku wiki lists this NID for
`SceKernelThreadMgr`, and `SceLibKernel_35D20E49` calls it for another thread's slot. The wiki gives the behavior:
NULL for a key above 255, NULL for an unknown or deleted thread, and the 4-byte slot of that thread otherwise.

Confidence: high. The log shows the call, the return of the stub, and the read at 0 in the next instructions.
There is no other error between them.

## Later errors and their cause

| Error | Caused by |
| --- | --- |
| `*** Crash: signal 11` | The data abort above |
| `run: ... did not end with an exit` (console log) | The crash |

## Files involved

| File | Function |
| --- | --- |
| `src/vita/hle/kernel.hook` | The import table, now with 0xbaca6891 |
| `src/vita/hle/kernel.c` | `vita_kernel_get_thread_tls_addr` (new) |
| `src/vita/hle/hle.c` | The stub that gives 0 for an import with no handler |

## Corrections

`vita_kernel_get_thread_tls_addr` in `kernel.c`, with the hook `0xbaca6891` in `kernel.hook`. The test is
`tests/vita_hle_tls.c` (`ctest -R vita_hle_tls`). It checks these:
- the worker's slot and the caller's slot differ,
- thid 0 gives the caller's slot,
- key 255 gives a slot, key 256 and -1 give NULL,
- an unknown thread and a deleted thread give NULL.

## Tests

- `vita_hle_tls` in the Windows x86-64 build of GitHub Actions (the `fork-windows.yml` workflow, "Test native tooling
  and indexed filesystems").
- The game itself did not run on this machine. The player must run the release build of the fork.

## Result

Expected: the main thread reads the worker's slot and finds no entry there, and the game goes on.
Observed: not yet. The player tests the release.

## Items that stay open

- The gpu-lost error of the nightly 5172f62 on Intel HD Graphics Gen11. The build c205775 opened the device with
  Vulkan 1.3, so it did not occur in this log. No cause is known.
- These imports also have no handler in the log: `SceLibRng` 0xb2700165, `SceAppMgrUser` 0x5f00f261 and
  0x67705391, `SceGxmInternalForVsh` 0xa04f5fac, `SceSharedFb` 0xb358e1b6 and 0x819954fb, `SceShellUtil` 0xe8ad11ec
  and 0xa9537233, `SceRegMgr` 0x16ddf3dc. Each returns 0. If the game aborts again, one of them can be the next cause.
