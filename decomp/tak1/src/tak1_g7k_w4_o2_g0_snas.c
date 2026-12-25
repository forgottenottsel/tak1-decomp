#include "ps2_types.h"

extern u8 av1_g_004100f8[];
extern u8 av1_g_00410118[];
extern u8 av1_g_00410420[];
extern u8 av1_g_00410f48[];
extern void av1_fn_0021d098(s32 a0);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0021d348(void *a0);
extern void av1_fn_0025d288(u8 *a0, s32 a1);
extern void av1_fn_0026b170(void *self);
extern void av1_fn_0026c550(u8 *a0, s32 a1);
extern void av1_fn_00298440(void *a0);
extern void av1_fn_002b2e10(u16 id);
extern void av1_fn_0033f680(u8 *self);

void func_0012FB10(u8 *a0) {
    s32 i;
    u8 *p;

    av1_fn_0033f680(a0 + 0x5780);
    av1_fn_0033f680(a0 + 0x5930);
    av1_fn_0033f680(a0 + 0x5c90);
    av1_fn_0033f680(a0 + 0x5ae0);
    av1_fn_0033f680(a0 + 0x5e40);

    p = a0 + 0x5ff0;
    for (i = 0; i < 9; i++) {
        av1_fn_0033f680(p);
        p += 0x1b0;
    }

    av1_fn_0033f680(a0 + 0x13c0);

    p = a0 + 0x1c0;
    for (i = 0; i < 9; i++) {
        av1_fn_0033f680(p);
        p += 0x200;
    }

    av1_fn_0033f680(a0 + 0x13c0);

    for (i = 0; i < 20; i++) {
        av1_fn_0033f680(a0 + 0x7430 + i * 0x1b0);
    }

    for (i = 0; i < 6; i++) {
        av1_fn_0033f680(a0 + 0x95f0 + i * 0x1b0);
    }

    *(s32 *)(a0 + 0xa018) = -1;
    *(s32 *)(a0 + 0xa010) = 0;
    *(s32 *)(a0 + 0xa014) = 0;
    a0[0xa01c] = 0;
    *(s32 *)(a0 + 0xa020) = 0;
    a0[0x1b0] = 0;
    a0[0xa024] = 1;
    a0[0xa025] = 0;
    a0[0xa026] = 0;
}
void func_0026ACF8(u8 *self, s32 flags) {
    u8 *list;
    u8 *arr;
    u8 *p;

    *((void **)(self + 8)) = av1_g_004100f8;
    if (*((s32 *)(self + 0xc)) != 0) {
        av1_fn_002b2e10(0x45);
    }
    if (*((s32 *)(self + 0x10)) != 0) {
        av1_fn_0021d098(*((s32 *)(self + 0x10)));
    }
    list = self + 0x44;
    av1_fn_0026b170(self);
    if (list[8] != 0) {
        while (*((u8 **)list) != 0) {
            u8 *node = *((u8 **)list);
            *((u8 **)list) = *((u8 **)(node + 0x44));
            if (*((u8 **)(list + 4)) == node) {
                *((u8 **)(list + 4)) = *((u8 **)(node + 0x40));
            } else {
                *((u8 **)(*((u8 **)(node + 0x44)) + 0x40)) = *((u8 **)(node + 0x40));
            }
            if (list[8] != 0) {
                if (node != 0) {
                    av1_fn_0026c550(node + 0x3c, 2);
                    av1_fn_0021d2b8(node);
                }
            } else {
                *((u8 **)(node + 0x40)) = 0;
                *((u8 **)(node + 0x44)) = 0;
            }
            *((s32 *)(list + 0xc)) -= 1;
        }
    }
    arr = self + 0x1c;
    if (arr != 0) {
        p = arr + 0x28;
        while (arr != p) {
            p -= 4;
            av1_fn_0026c550(p, 0);
        }
    }
    *((void **)(self + 8)) = av1_g_00410118;
    if ((flags & 1) != 0) {
        av1_fn_0021d2b8(self);
    }
}
void func_00291130(u8 *self, s32 flags) {
    *((void **)self) = av1_g_00410f48;
    av1_fn_00298440(self);
    if (*((void **)(self + 0x24)) != 0) {
        av1_fn_0021d348(*((void **)(self + 0x24)));
    }
    if (*((void **)(self + 0x20)) != 0) {
        av1_fn_0021d348(*((void **)(self + 0x20)));
    }
    if (*((void **)(self + 0x1c)) != 0) {
        av1_fn_0021d348(*((void **)(self + 0x1c)));
    }
    if (*((void **)(self + 0xc)) != 0) {
        av1_fn_0021d348(*((void **)(self + 0xc)));
    }
    if (*((void **)(self + 0x10)) != 0) {
        av1_fn_0021d348(*((void **)(self + 0x10)));
    }
    if (*((u8 **)(self + 0x18)) != 0) {
        u8 *p = *((u8 **)(self + 0x18)) + *((s32 *)(*((u8 **)(self + 0x18)) - 0x10)) * 0x1c;
        while (*((u8 **)(self + 0x18)) != p) {
            u8 *vt;
            p -= 0x1c;
            vt = *((u8 **)(p + 0x18));
            (*((void (**)(void *, s32))(vt + 0xc)))(p + *((s16 *)(vt + 8)), 0);
        }
        av1_fn_0021d348(*((u8 **)(self + 0x18)) - 0x10);
    }
    if (*((u8 **)(self + 0x14)) != 0) {
        u8 *p = *((u8 **)(self + 0x14)) + *((s32 *)(*((u8 **)(self + 0x14)) - 0x10)) * 4;
        while (*((u8 **)(self + 0x14)) != p) {
            p -= 4;
            av1_fn_0025d288(p, 0);
        }
        av1_fn_0021d348(*((u8 **)(self + 0x14)) - 0x10);
    }
    *((void **)self) = av1_g_00410420;
    if ((flags & 1) != 0) {
        av1_fn_0021d2b8(self);
    }
}
