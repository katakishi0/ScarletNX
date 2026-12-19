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
