#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0040f0a0[];
extern s32 av1_fn_0021d158(s32 n);
extern void av1_fn_00238d98(s32 a0, s32 a1, s32 a2, s32 a3);

#define VT(o) (*(s32 *)PS2_PTR((o) + 0x30))
#define VC1(o, a) PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(VT(o) + 0x14))((o) + *(s16 *)PS2_PTR(VT(o) + 0x10), (a))
#define VC0(o) PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(VT(o) + 0x14))((o) + *(s16 *)PS2_PTR(VT(o) + 0x10))
#define VC2(o, a) PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(VT(o) + 0x1c))((o) + *(s16 *)PS2_PTR(VT(o) + 0x18), (a))

static inline s32 nz(s32 v) { return v != 0; }

static inline s32 pool_get(s32 pool) {
    s32 r;
    if (!((u32)(*(s32 *)PS2_PTR(pool + 0xc) + 0x40) < *(u32 *)PS2_PTR(pool + 0x14))) {
        r = 0;
    } else {
        s32 p = *(s32 *)PS2_PTR(pool) + *(s32 *)PS2_PTR(pool + 0xc);
        *(s32 *)PS2_PTR(p + 4) = *(s32 *)PS2_PTR(pool + 0x10);
        *(s32 *)PS2_PTR(pool + 0x10) = *(s32 *)PS2_PTR(pool + 0xc);
        *(s32 *)PS2_PTR(pool + 0xc) = *(s32 *)PS2_PTR(pool + 0xc) + 0x40;
        *(s32 *)PS2_PTR(p + 8) = *(s32 *)PS2_PTR(pool + 0xc);
        *(s32 *)PS2_PTR(p + 0xc) = *(s32 *)PS2_PTR(pool + 0xc);
        r = p;
    }
    return r;
}

static inline void node_init(s32 r, s32 owner) {
    *(s32 *)PS2_PTR(r) = owner;
    *(s32 *)PS2_PTR(r + 0x20) = 0;
    *(s32 *)PS2_PTR(r + 0x10) = PS2_ADDR(av1_g_0040f0a0);
    *(s32 *)PS2_PTR(r + 0x24) = 0;
    *(s32 *)PS2_PTR(r + 0x28) = 0;
    *(s32 *)PS2_PTR(r + 0x2c) = 0;
    *(s32 *)PS2_PTR(r + 0x30) = 0;
    *(s32 *)PS2_PTR(r + 0x34) = 0;
    *(u8 *)PS2_PTR(r + 0x3c) = 0;
}

s64 func_00238B80(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 h0;
    s32 h1;
    s32 r;
    s64 res;
    h0 = VC0(a0);
    if (h0 == 0) return 0;
    h1 = VC1(a1, a0);
    if (h1 == 0) {
        VC2(a0, 0);
        return 0;
    }
    if (a3) {
        s32 q = pool_get(a3);
        if (q) node_init(q, a3);
        r = q;
    } else {
        s32 q = av1_fn_0021d158(0x40);
        node_init(q, 0);
        r = q;
    }
    *(s32 *)PS2_PTR(a2) = r;
    if (r == 0) {
        VC2(a0, 0);
        VC2(a1, 0);
        return 0;
    }
    av1_fn_00238d98(r, h0, h1, a3);
    res = 0;
    if (VC2(a0, *(s32 *)PS2_PTR(a2))) res = nz(VC2(a1, *(s32 *)PS2_PTR(a2)));
    return res;
}
