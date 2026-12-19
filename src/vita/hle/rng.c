/* SPDX-License-Identifier: GPL-3.0-or-later
   Copyright 2026 the ScarletNX contributors */
/* SceLibRng: cryptographically strong random bytes for Vita titles. */
#include "vita/hle/hle.h"
#include "vita/hle/hle.hook.h"
#include <openssl/rand.h>

#define SCE_RNG_ERROR_INVALID_POINTER 0x80010016u
#define SCE_RNG_ERROR_FAILED 0x800F0001u

uint32_t vita_rng_get_random_number(VitaProcess* p, VitaThread* t, uint32_t dst, uint32_t length) {
    (void)t;
    if (length && (!dst || !vita_mapped(p, dst, length))) return SCE_RNG_ERROR_INVALID_POINTER;
    if (!length) return 0;
    return RAND_bytes(vita_ptr(p, dst), (int)length) == 1 ? 0 : SCE_RNG_ERROR_FAILED;
}
