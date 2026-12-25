#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } M3;
extern s32 av1_fn_002be150(s32 a0, s32 a1, void *a2);
extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002dcd88(s32 a0, s32 a1, void *a2);
extern void av1_fn_002dcf20(s32 a0, s32 a1, void *a2);
extern void av1_fn_0021d348(s32 a0);
static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) { ps2_u128 q; PS2_MMI_PEXTLW_NV(q, z, x); PS2_MMI_PEXTLW_NV(q, y, q); return q; }
static __inline__ void mm(f32 *d, const f32 *a, const f32 *b) {
    d[0] = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
    d[1] = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
    d[2] = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];
    d[3] = a[3] * b[0] + a[4] * b[3] + a[5] * b[6];
    d[4] = a[3] * b[1] + a[4] * b[4] + a[5] * b[7];
    d[5] = a[3] * b[2] + a[4] * b[5] + a[5] * b[8];
    d[6] = a[6] * b[0] + a[7] * b[3] + a[8] * b[6];
    d[7] = a[6] * b[1] + a[7] * b[4] + a[8] * b[7];
    d[8] = a[6] * b[2] + a[7] * b[5] + a[8] * b[8];
}

void func_001600E0(s32 a0, s32 a1) {
    u8 own[4];
    M3 l;
    u8 id[4];
    M3 w;
    s32 nm = av1_fn_002be150(a0, a1, own);
    u8 *o = (u8 *)PS2_PTR(av1_fn_002be098(a0, a1));
    av1_fn_002dcd88(PS2_ADDR(o), nm, id);
    av1_fn_002dcf20(PS2_ADDR(o), id[0], &l);
        { M3 t; mm(t.m, l.m, (const f32 *)(const void *)(o + 0x50)); w = t; }
    PS2_SQ(o + 0x4090, pk(w.m[6], w.m[7], w.m[8]));
    if (own[0] != 0 && nm != 0) av1_fn_0021d348(nm);
}
