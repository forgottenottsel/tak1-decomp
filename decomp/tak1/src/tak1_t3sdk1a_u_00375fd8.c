#include "ps2_types.h"

struct s_00375fd8 {
    s64 f0;
    u32 f8;
    u32 fc;
    s32 f10;
    s32 f14;
    s64 f18;
    s32 f20;
    u32 f24;
    u32 f28;
};

extern void av1_fn_00375ea8(void *p, s32 a1);

void func_00375FD8(struct s_00375fd8 *p, s32 a1) {
    s64 v = p->f18 + (a1 << 3);
    u32 u;
    p->f0 = 0;
    p->f10 = 0;
    p->f18 = v;
    u = p->f8 + (u32)(v >> 3);
    p->fc = u;
    if (u >= p->f24) {
        p->fc = u - p->f28;
    }
    av1_fn_00375ea8(p, 0);
}
