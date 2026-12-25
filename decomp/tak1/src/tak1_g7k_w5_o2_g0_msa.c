#include "ps2_types.h"

extern s32 av1_fn_002f7ae8(const s32 *p0);
extern u32 av1_g_0042c698;
extern void av1_fn_002df488(void *a0, s32 a1, void *a2);
extern void av1_fn_002df550(u8 *self, u8 *prev);
extern void av1_fn_002e72b0(s32 a0, u8 *a1, u8 **a2, s32 a3, s32 *t0);

void func_002E7508(s32 a0, u8 *a1, u8 *a2, u8 *a3, u8 **t0, s32 t1, s32 *t2) {
    u8 *node = *(u8 **)(a2 + 0x1dc);
    u8 *child;

    if (a2 != a1) {
        func_002E7508(a0, a1, *(u8 **)(node + 0x1c), a2, t0, t1, t2);
    }

    if (*(s32 *)(node + 0x40) != t1) {
        av1_fn_002df488(node, t1, *t0);
        *(s32 *)(node + 0x40) = t1;
    } else if (*(u8 **)(node + 0x10) != *t0) {
        av1_fn_002df550(node, *t0);
    }
    *t0 = node;

    for (child = *(u8 **)(node + 0x28); child != 0; child = *(u8 **)(node + 0x24)) {
        node = *(u8 **)(child + 0x1dc);
        if (child != a3) {
            if (*(u32 *)(child + 0x10) & av1_g_0042c698) {
                if (node != 0) {
                    if (av1_fn_002f7ae8(t2)) {
                        *(u8 **)(t2 + 1) = node;
                        *(u8 **)(t2 + 0) = node;
                        *(u8 **)(node + 0x44) = 0;
                        *(u8 **)(node + 0x48) = 0;
                    } else {
                        *(u8 **)(node + 0x44) = 0;
                        *(u8 **)(node + 0x48) = *(u8 **)(t2 + 1);
                        *(u8 **)(*(u8 **)(t2 + 1) + 0x44) = node;
                        *(u8 **)(t2 + 1) = node;
                    }
                }
            } else {
                if (*(s32 *)(node + 0x40) != t1) {
                    av1_fn_002df488(node, t1, *t0);
                    *(s32 *)(node + 0x40) = t1;
                } else if (*(u8 **)(node + 0x10) != *t0) {
                    av1_fn_002df550(node, *t0);
                }
                *t0 = node;
                if (*(u8 **)(node + 0x28) != 0) {
                    av1_fn_002e72b0(a0, *(u8 **)(node + 0x28), t0, t1, t2);
                }
            }
        }
    }
}
