#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;
extern void av1_fn_00255e00(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern u64 av1_g_0042cc30;

static __inline__ void put_255c48(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    pk = (i << 4) + av1_gp_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_gp_00428ad0 = i + 1;
}

typedef struct { u64 d; u64 r; } GQ;

static __inline__ void putS(u64 val, u64 reg) {
    s32 i;
    GQ *q;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    q = (GQ *)PS2_PTR((i << 4) + av1_gp_00428ad4);
    q->r = reg;
    q->d = val;
    av1_gp_00428ad0 = i + 1;
}

void func_00255C48(s32 a0, s32 a1, s32 a2, u8 a3) {
    s32 m = a3;
    if (m != 0x31) {
        if (m < 0x32) m = (m == 0x30) ? 0 : m;
    } else {
        m = 0;
    }
    put_255c48(((u64)0xc040 << 17) | 0x8080, 1);
    put_255c48(((u64)0x8000 << 24) | 0xa4, 0x42);
    av1_fn_00255e00(a0, a1, a2, m, 1);
    putS(0, 0x3f);
    put_255c48(av1_g_0042cc30, 1);
    put_255c48(((u64)0x8000 << 24) | 0x44, 0x42);
}
