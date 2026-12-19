/* SPDX-License-Identifier: GPL-3.0-or-later
   Copyright 2026 the ScarletNX contributors */
/* SceRegMgr: static registry queries used by shell-facing Vita software. */
#include "vita/hle/hle.h"
#include "vita/hle/hle.hook.h"

uint32_t vita_regmgr_get_reg_version(VitaProcess* p, VitaThread* t) {
    (void)p;
    (void)t;
    return 0;
}

uint32_t vita_regmgr_is_blue_screen(VitaProcess* p, VitaThread* t) {
    (void)p;
    (void)t;
    return 0;
}

/* sceRegMgrGetKeyInt(const char* category, const char* name, int* value).
   There is no Vita registry database in the standalone runtime. Returning a
   real missing-key error is safer than returning success with an invented
   value that shell code could interpret as a security or regional setting. */
uint32_t vita_regmgr_get_key_int(VitaProcess* p, VitaThread* t, uint32_t category, uint32_t name,
                                 uint32_t value) {
    (void)p;
    (void)t;
    (void)category;
    (void)name;
    (void)value;
    return 0x80010002u; /* SCE_ERROR_ERRNO_ENOENT */
}
