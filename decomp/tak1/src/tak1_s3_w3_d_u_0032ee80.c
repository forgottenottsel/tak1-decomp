#include "ps2_types.h"

extern u32 av1_g_0042c688;
extern u32 av1_g_0042c6c0;
extern u32 av1_g_0042c6d8;

typedef u32 (*VFn_32ee80)(void *);

typedef struct {
    u32 v;
} __attribute__((aligned(16))) Mask;

void func_0032EE80(u8 *a0) {
    u8 *vt = *(u8 **)(a0 + 0x30);
    u32 flags = (*(VFn_32ee80 *)(vt + 0x1bc))(a0 + *(s16 *)(vt + 0x1b8));
    Mask m;
    Mask t1;
    Mask t2;
    m.v = 0;
    if (flags & 1) {
        m.v = *(u32 *)(a0 + 0x3e0);
    }
    if (flags & 2) {
        m.v |= av1_g_0042c6d8;
    }
    if (flags & 4) {
        m.v |= av1_g_0042c688;
    }
    t2.v = *(u32 *)(a0 + 0x3e0) & av1_g_0042c6c0;
    t1.v = t2.v;
    m.v |= t1.v;
    *(u32 *)(a0 + 0x14) = m.v;
}
