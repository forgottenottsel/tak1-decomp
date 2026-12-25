#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_002d57e8(s32 mem, const char *name, ps2_u128 *points, s32 count, s32 flags);
extern s32 av1_fn_00380e38(void *dst, s32 value, s32 size);
extern u8 av1_g_0042b410[]; /* "Beam attach" */

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))
#define POINTS 10

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 f) {
    ps2_u128 r;
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, f);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

/* Creates the "Beam attach" shape around the current beam point, along the horizontal direction to the target. */
void func_00323E78(s32 self) {
    if (S32_AT(self, 0x690) & 1) {
        s32 i = POINTS - 1;
        ps2_u128 at = VEC_AT((S32_AT(self, 0x698) << 4) + S32_AT(self, 0x69c), 0);
        ps2_u128 points[POINTS];
        s32 owner = self + 0x4a0;

        for (; i != -1; i--) {
        }
        av1_fn_00380e38(points, 0, sizeof(points));
        points[2] = vec_sub(VEC_AT(S32_AT(owner, 0xc), 0x30), at);
        PS2_VU0J_SETI_K(y, points[2], 0.0f);
        points[2] = vec_scale(points[2], 0.25f);
        points[4] = vec_scale(points[2], -1.0f);
        points[5] = vec_add(at, points[2]);
        points[6] = at;
        points[7] = vec_add(at, points[4]);
        points[9] = points[0];
        S32_AT(self, 0x6c0) = av1_fn_002d57e8(av1_fn_0021d158(0x90), (const char *)av1_g_0042b410, points, POINTS, 0);
    }
}
