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
