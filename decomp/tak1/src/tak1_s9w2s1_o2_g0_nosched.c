#include "ps2_types.h"

extern void av1_s9w2s1_fn_0021d2b8(void *a0);
extern void av1_s9w2s1_fn_00267a30(void *self);

void av1_s9w2s1_002678e8(void *arg0, s32 arg1) {
    u8 *p;
    u8 *list1;
    u8 *node;

    p = (u8 *)arg0;
    list1 = p + 0x10;
    av1_s9w2s1_fn_00267a30(p);

    if (*(u8 *)(list1 + 8) != 0 && *(void **)(p + 0x10) != NULL) {
        do {
            node = *(u8 **)(list1 + 0);
            *(void **)(list1 + 0) = *(void **)(node + 0x18C);
            if (*(void **)(list1 + 4) == node) {
                *(void **)(list1 + 4) = *(void **)(node + 0x188);
            } else {
                *(void **)(*(u8 **)(node + 0x18C) + 0x188) = *(void **)(node + 0x188);
            }
            if (*(u8 *)(list1 + 8) != 0) {
                av1_s9w2s1_fn_0021d2b8(node);
            } else {
                *(void **)(node + 0x18C) = NULL;
                *(void **)(node + 0x188) = NULL;
            }
            *(s32 *)(list1 + 0xC) -= 1;
        } while (*(void **)(list1 + 0) != NULL);
    }

    if (*(u8 *)(p + 8) != 0 && *(void **)(p + 0) != NULL) {
        do {
            node = *(u8 **)(p + 0);
            *(void **)(p + 0) = *(void **)(node + 0xC);
            if (*(void **)(p + 4) == node) {
                *(void **)(p + 4) = *(void **)(node + 8);
            } else {
                *(void **)(*(u8 **)(node + 0xC) + 8) = *(void **)(node + 8);
            }
            if (*(u8 *)(p + 8) != 0) {
                av1_s9w2s1_fn_0021d2b8(node);
            } else {
                *(void **)(node + 0xC) = NULL;
                *(void **)(node + 8) = NULL;
            }
            *(s32 *)(p + 0xC) -= 1;
        } while (*(void **)(p + 0) != NULL);
    }

    if (arg1 & 1) {
        av1_s9w2s1_fn_0021d2b8(p);
    }
}
