/* SPDX-License-Identifier: GPL-3.0-or-later
   Copyright 2026 the ScarletNX contributors */
/* _sceKernelGetThreadTLSAddr (SceThreadmgr, NID 0xBACA6891) on a process the test makes: the 4-byte slot of the
   thread it names, the caller's slot for thid 0, NULL for a key above 255 (libkernel's own check, henkaku wiki
   SceLibKernel) and for a thread that is gone. The slots of two threads differ, so a wrong thread reads another
   thread's slot */
#include "vita/hle/hle.h"
#include "vita/runtime/process.h"
#include "common/utilities/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expression)                                                                                              \
    do {                                                                                                               \
        if (!(expression)) {                                                                                           \
            fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expression);                                           \
            return 1;                                                                                                  \
        }                                                                                                              \
    } while (0)

/* the import named name, called by t with the args in r0 to r3 */
static uint32_t call(VitaProcess* p, VitaThread* t, const char* name, uint32_t r0, uint32_t r1) {
    const VitaHle* h = vita_hle_table;
    while (h->name && strcmp(h->name, name)) ++h;
    if (!h->name) {
        fprintf(stderr, "vita_hle_tls: no import %s\n", name);
        exit(1);
    }
    t->cpu.r[0] = r0, t->cpu.r[1] = r1, t->cpu.r[2] = 0, t->cpu.r[3] = 0;
    p->current = t;
    uint32_t r = h->function(p, t);
    p->current = NULL;
    return r;
}

int main(void) {
    char error[256] = "", *root = snx_temp_dir(NULL), *folder;
    CHECK(root);
    folder = snx_path_join(root, "tls");
    CHECK(folder && !snx_mkdirs(folder));
    VitaImage image = {0};
    VitaProcess* p = vita_process_new(&image, folder, error, sizeof error);
    CHECK(p);
    VitaThread* t = &p->threads[0];
    t->cpu.r[13] -= 0x100;
    uint32_t mem = vita_alloc(p, &p->user, 0x1000, 0x1000);
    CHECK(mem);
    memcpy(vita_ptr(p, mem), "worker", 7);
    uint32_t worker = call(p, t, "sceKernelCreateThread", mem, 0x81000000u);
    CHECK(!(worker & 0x80000000u));
    VitaThread* w = vita_thread(p, worker);
    CHECK(w && w->tls != t->tls);

    /* the worker's slot 137 and the caller's, which differ */
    uint32_t slot = call(p, t, "_sceKernelGetThreadTLSAddr", worker, 137);
    CHECK(slot == w->tls + 137 * 4);
    vita_write32(p, slot, 0x5eed0000u + 137);
    CHECK(vita_read32(p, call(p, t, "_sceKernelGetThreadTLSAddr", worker, 137)) == 0x5eed0000u + 137);
    CHECK(call(p, t, "_sceKernelGetThreadTLSAddr", 0, 137) == t->tls + 137 * 4);
    CHECK(vita_read32(p, t->tls + 137 * 4) == 0);

    /* the ends of the keys, and what gives no slot */
    CHECK(call(p, t, "_sceKernelGetThreadTLSAddr", worker, 255) == w->tls + 255 * 4);
    CHECK(call(p, t, "_sceKernelGetThreadTLSAddr", worker, 256) == 0);
    CHECK(call(p, t, "_sceKernelGetThreadTLSAddr", worker, -1) == 0);
    CHECK(call(p, t, "_sceKernelGetThreadTLSAddr", 0x12345678u, 1) == 0); /* no such thread */
    CHECK(call(p, t, "sceKernelDeleteThread", worker, 0) == 0);
    CHECK(call(p, t, "_sceKernelGetThreadTLSAddr", worker, 1) == 0); /* a deleted one */

    vita_process_free(p);
    free(folder);
    CHECK(!snx_remove_tree(root));
    puts("vita_hle_tls: passed");
    return 0;
}
