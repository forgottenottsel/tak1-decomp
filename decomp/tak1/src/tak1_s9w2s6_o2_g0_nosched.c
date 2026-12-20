#include "ps2_types.h"

extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0026cbc0(void);
extern void av1_s9w2s6_fn_0021d2b8(void *a0);
extern void av1_s9w2s6_fn_0026cbc0(void);

void av1_s9w2s6_0026c9f8(void *arg0, s32 arg1) {
    u8 *s0;
    u8 *node;

    s0 = (u8 *)arg0 + 0x2C0;
    av1_s9w2s6_fn_0026cbc0();
    if (*(u8 *)(s0 + 8) != 0 && *(void **)((u8 *)arg0 + 0x2C0) != NULL) {
        do {
            node = *(u8 **)s0;
            *(void **)s0 = *(void **)(node + 0x28);
            if (*(void **)(s0 + 4) == (void *)node) {
                *(void **)(s0 + 4) = *(void **)(node + 0x24);
            } else {
                *(void **)((u8 *)*(void **)(node + 0x28) + 0x24) = *(void **)(node + 0x24);
            }
            if (*(u8 *)(s0 + 8) != 0) {
                av1_s9w2s6_fn_0021d2b8(node);
            } else {
                *(void **)(node + 0x28) = NULL;
                *(void **)(node + 0x24) = NULL;
            }
            *(s32 *)(s0 + 0xC) = *(s32 *)(s0 + 0xC) - 1;
        } while (*(void **)s0 != NULL);
    }

    s0 = (u8 *)arg0 + 0x2A4;
    if (*(u8 *)(s0 + 8) != 0 && *(void **)((u8 *)arg0 + 0x2A4) != NULL) {
        do {
            node = *(u8 **)s0;
            *(void **)s0 = *(void **)(node + 0x74);
            if (*(void **)(s0 + 4) == (void *)node) {
                *(void **)(s0 + 4) = *(void **)(node + 0x70);
            } else {
                *(void **)((u8 *)*(void **)(node + 0x74) + 0x70) = *(void **)(node + 0x70);
            }
            if (*(u8 *)(s0 + 8) != 0) {
                av1_s9w2s6_fn_0021d2b8(node);
            } else {
                *(void **)(node + 0x74) = NULL;
                *(void **)(node + 0x70) = NULL;
            }
            *(s32 *)(s0 + 0xC) = *(s32 *)(s0 + 0xC) - 1;
        } while (*(void **)s0 != NULL);
    }

    if (*(u8 *)((u8 *)arg0 + 8) != 0 && *(void **)arg0 != NULL) {
        do {
            node = *(u8 **)arg0;
            *(void **)arg0 = *(void **)(node + 0x84);
            if (*(void **)((u8 *)arg0 + 4) == (void *)node) {
                *(void **)((u8 *)arg0 + 4) = *(void **)(node + 0x80);
            } else {
                *(void **)((u8 *)*(void **)(node + 0x84) + 0x80) = *(void **)(node + 0x80);
            }
            if (*(u8 *)((u8 *)arg0 + 8) != 0) {
                av1_s9w2s6_fn_0021d2b8(node);
            } else {
                *(void **)(node + 0x84) = NULL;
                *(void **)(node + 0x80) = NULL;
            }
            *(s32 *)((u8 *)arg0 + 0xC) = *(s32 *)((u8 *)arg0 + 0xC) - 1;
        } while (*(void **)arg0 != NULL);
    }

    if (arg1 & 1) {
        av1_s9w2s6_fn_0021d2b8(arg0);
    }
}
