/* SPDX-License-Identifier: GPL-3.0-or-later
   Copyright 2026 the ScarletNX contributors */
/* SceAppMgrUser: storage information for the offline Vita filesystem. */
#include "vita/hle/hle.h"
#include "vita/hle/hle.hook.h"

#define SCE_APPMGR_ERROR_PARAM 0x80802002u
#define VITA_UX0_SIZE (16ull * 1024 * 1024 * 1024)
#define VITA_UX0_FREE (8ull * 1024 * 1024 * 1024)

uint32_t vita_appmgr_get_dev_info(VitaProcess* p, VitaThread* t, uint32_t dev, uint32_t max_size,
                                  uint32_t free_size) {
    (void)t;
    if (!dev || !max_size || !free_size || !vita_mapped(p, max_size, 8) || !vita_mapped(p, free_size, 8))
        return SCE_APPMGR_ERROR_PARAM;
    vita_write64(p, max_size, VITA_UX0_SIZE);
    vita_write64(p, free_size, VITA_UX0_FREE);
    return 0;
}

/* sceAppMgrGetBudgetInfo(SceAppMgrBudgetInfo*): the VitaXMB shell asks for
   the memory budget while constructing its status screen. The public struct
   is 0x88 bytes; zero reserved fields and report the standalone runtime's
   conservative user-memory budget. */
#define APPMGR_BUDGET_SIZE 0x88u
#define VITA_USER_MEMORY (256u * 1024 * 1024)
#define VITA_USER_FREE (192u * 1024 * 1024)

uint32_t vita_appmgr_get_budget_info(VitaProcess* p, VitaThread* t, uint32_t info) {
    (void)t;
    if (!info || !vita_mapped(p, info, APPMGR_BUDGET_SIZE)) return SCE_APPMGR_ERROR_PARAM;
    memset(vita_ptr(p, info), 0, APPMGR_BUDGET_SIZE);
    vita_write32(p, info, 0);       /* app_mode: normal application */
    vita_write32(p, info + 8, VITA_USER_MEMORY);
    vita_write32(p, info + 12, VITA_USER_FREE);
    vita_write32(p, info + 20, VITA_USER_MEMORY);
    vita_write32(p, info + 24, VITA_USER_FREE);
    return 0;
}
