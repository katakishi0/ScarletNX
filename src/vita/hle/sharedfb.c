/* SPDX-License-Identifier: GPL-3.0-or-later
   Copyright 2026 the ScarletNX contributors */
/* SceSharedFb: a small standalone substitute for the shell-owned framebuffer
   service. GXM supplies the actual 960x544 backing store when the title begins
   its shared-framebuffer scene. */
#include "vita/hle/hle.h"
#include "vita/hle/hle.hook.h"

#define SCE_APPMGR_ERROR_PARAM 0x80802002u
#define SCE_SHARED_FB_STANDALONE_ID 1u

uint32_t vita_sharedfb_open(VitaProcess* p, VitaThread* t, int32_t a1, int32_t sysver) {
    (void)p;
    (void)t;
    (void)a1;
    (void)sysver;
    return SCE_SHARED_FB_STANDALONE_ID;
}

uint32_t vita_sharedfb_begin(VitaProcess* p, VitaThread* t, uint32_t shared_fb_id, uint32_t info) {
    (void)p;
    (void)t;
    (void)info;
    return shared_fb_id == SCE_SHARED_FB_STANDALONE_ID ? 0 : SCE_APPMGR_ERROR_PARAM;
}

uint32_t vita_sharedfb_end(VitaProcess* p, VitaThread* t, uint32_t shared_fb_id) {
    (void)p;
    (void)t;
    return shared_fb_id == SCE_SHARED_FB_STANDALONE_ID ? 0 : SCE_APPMGR_ERROR_PARAM;
}

uint32_t vita_sharedfb_get_info(VitaProcess* p, VitaThread* t, uint32_t shared_fb_id, uint32_t info) {
    (void)p;
    (void)t;
    (void)shared_fb_id;
    (void)info;
    return SCE_APPMGR_ERROR_PARAM;
}
