/* SPDX-License-Identifier: GPL-3.0-or-later
   Copyright 2026 the ScarletNX contributors */
/* SceSharedFb: the Vita shell's shared framebuffer service. The shell is not present in a
   standalone Vita title run, so refusing these calls is safer than the generic HLE fallback,
   which returns zero and falsely reports a valid framebuffer. */
#include "vita/hle/hle.h"
#include "vita/hle/hle.hook.h"

#define SCE_APPMGR_ERROR_PARAM 0x80802002u

uint32_t vita_sharedfb_open(VitaProcess* p, VitaThread* t, int32_t a1, int32_t sysver) {
    (void)p;
    (void)t;
    (void)a1;
    (void)sysver;
    return SCE_APPMGR_ERROR_PARAM;
}

uint32_t vita_sharedfb_begin(VitaProcess* p, VitaThread* t, uint32_t shared_fb_id, uint32_t info) {
    (void)p;
    (void)t;
    (void)shared_fb_id;
    (void)info;
    return SCE_APPMGR_ERROR_PARAM;
}

uint32_t vita_sharedfb_end(VitaProcess* p, VitaThread* t, uint32_t shared_fb_id) {
    (void)p;
    (void)t;
    (void)shared_fb_id;
    return SCE_APPMGR_ERROR_PARAM;
}

uint32_t vita_sharedfb_get_info(VitaProcess* p, VitaThread* t, uint32_t shared_fb_id, uint32_t info) {
    (void)p;
    (void)t;
    (void)shared_fb_id;
    (void)info;
    return SCE_APPMGR_ERROR_PARAM;
}
