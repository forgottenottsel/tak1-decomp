#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);
extern s32 av1_fn_002be530(s32 params, s32 kind, const char *name);
extern s32 av1_fn_002bdf98(s32 ctx, s32 idx, s32 obj);
extern const char av1_g_003f9518[];
extern s32 av1_g_0042c820[2];
extern s32 av1_g_0042ad84;

#define W_1779c8(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* Squared distance between two points, xyz only, as raw float bits. */
static __inline__ s32 dist_sq_1779c8(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(bits, d);
    return bits;
}

static __inline__ ps2_u128 with_x(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(x, v, f); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(y, v, f); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(z, v, f); return v; }

/* Script function: pops a point and returns the nearest egg layer (kind 0x15 with the boss-fight parameter)
 * within 5 units of it, or 0. */
void func_001779C8(s32 self, s32 idx) {
    ps2_u128 v, point;
    s32 best = 0;
    f32 best_sq = 1.0e20f;
    s32 node;

#if !defined(__mips__)
    v = PS2_U128_ZERO;
#endif
    v = with_x(v, av1_fn_002be0f8(self, idx));
    v = with_y(v, av1_fn_002be0f8(self, idx));
    v = with_z(v, av1_fn_002be0f8(self, idx));
    point = v;

    node = W_1779c8(av1_g_0042ad84, 0x2c);
    while (node != 0) {
        const s32 *cls = av1_g_0042c820; /* class test: value, mask */
        s32 obj = W_1779c8(node, 0);
        if ((W_1779c8(obj, 0) & cls[1]) == av1_g_0042c820[0] && W_1779c8(obj, 0x268) == 0x15 && av1_fn_002be530(W_1779c8(obj, 0xa4), 3, av1_g_003f9518)) {
            f32 sq;
            PS2_FPU_MTC1(sq, dist_sq_1779c8((const ps2_u128 *)PS2_PTR(obj + 0x40), &point));
            if (sq < best_sq) {
                best_sq = sq;
                best = obj;
            }
        }
        if (node != 0) node = W_1779c8(node, 0x14);
        else node = W_1779c8(av1_g_0042ad84, 0x2c);
    }
    if (best_sq > 25.0f) best = 0;
    av1_fn_002bdf98(self, idx, best);
}
