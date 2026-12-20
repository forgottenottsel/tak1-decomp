#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00428590[];
extern s32 av1_fn_00382258(s32 a0, const char *fmt, ...);
extern u8 av1_g_004285a0[];

typedef struct {
    f32 x, y, z;
} V3_22e2e8;

static __inline__ void vset_22e2e8(V3_22e2e8 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void vsq_22e2e8(V3_22e2e8 *o, const V3_22e2e8 *a) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    o->x = x * x;
    o->y = y * y;
    o->z = z * z;
}

static __inline__ void vscale_22e2e8(V3_22e2e8 *o, const V3_22e2e8 *a, f32 s) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    o->x = x * s;
    o->y = y * s;
    o->z = z * s;
}

static __inline__ f32 vsum_22e2e8(const V3_22e2e8 *a) {
    return a->x + a->y + a->z;
}

s32 func_0022E2E8(s32 a0, s32 str) {
    V3_22e2e8 in;
    V3_22e2e8 sq;
    V3_22e2e8 *v;
    V3_22e2e8 *p;
    if (*(s32 *)PS2_PTR(a0) & 1) return 0;
    if (av1_fn_00382258(str, (const char *)av1_g_00428590, &in.x, &in.y, &in.z) != 3 &&
        av1_fn_00382258(str, (const char *)av1_g_004285a0, &in.x, &in.y, &in.z) != 3) {
        return 0;
    }
    p = (V3_22e2e8 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x40));
    vset_22e2e8(p, in.x, in.y, in.z);
    p = &sq;
    if (*(u8 *)PS2_PTR(a0 + 0x44) != 0) {
        V3_22e2e8 r;
        f32 inv;
        f32 len;
        v = (V3_22e2e8 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x40));
        vsq_22e2e8(&sq, v);
        PS2_FPU_SQRT_S(len, p->x + p->y + p->z);
        inv = 1.0f / len;
        vscale_22e2e8(&r, v, inv);
        *v = r;
        sq = *v;
    }
    return 1;
}
