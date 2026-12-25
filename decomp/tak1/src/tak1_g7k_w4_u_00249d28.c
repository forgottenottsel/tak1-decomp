#include "ps2_types.h"

extern u8 av1_g_00408e68[];
extern u8 av1_g_0040f088[];
extern void av1_fn_0021d2b8(void *a0);

typedef void (*VFn249D28)(u8 *, s32);

static inline void call_vfn_249d28(u8 *p, s32 v) {
    u8 *vt = *(u8 **)(p + 0x10);
    s16 adj = *(s16 *)(vt + 8);
    VFn249D28 fn = *(VFn249D28 *)(vt + 0xc);
    fn(p + adj, v);
}

void func_00249D28(u8 *self, s32 flags) {
    *(u8 **)(self + 0x10) = av1_g_0040f088;
    if (self[0x38] != 0) {
        u8 *p = *(u8 **)(self + 0x28);
        if (p != 0) {
            if (*(u8 **)p != 0) {
                u8 *list;
                u32 off;
                call_vfn_249d28(p, 2);
                list = *(u8 **)p;
                off = *(u32 *)(p + 0xc);
                if (off == *(u32 *)(list + 0xc)) {
                    u32 next = *(u32 *)(p + 4);
                    *(u32 *)(list + 0x10) = next;
                    if (next == 0xffffffffu) {
                        *(u32 *)(list + 0xc) = 0;
                    } else {
                        u32 prev = *(u32 *)(*(u8 **)list + next + 0xc);
                        *(u32 *)(list + 0xc) = prev;
                        *(u32 *)(*(u8 **)list + next + 8) = prev;
                    }
                } else {
                    *(u32 *)(*(u8 **)list + *(u32 *)(p + 8) + 4) = *(u32 *)(p + 4);
                    if (*(u32 *)(p + 4) != 0xffffffffu) {
                        *(u32 *)(*(u8 **)list + *(u32 *)(p + 4) + 8) = *(u32 *)(p + 8);
                    }
                }
            } else {
                call_vfn_249d28(p, 3);
            }
        }
    }
    *(u8 **)(self + 0x10) = av1_g_00408e68;
    if ((flags & 1) != 0) {
        av1_fn_0021d2b8(self);
    }
}
