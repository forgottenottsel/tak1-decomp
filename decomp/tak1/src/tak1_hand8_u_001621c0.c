#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern void av1_fn_002bdf98(s32 rd, s32 ctx, s32 result);
extern s32 av1_fn_002be098(s32 rd, s32 ctx);
extern void av1_fn_0032ba48(s32 src, s32 *hit, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern f32 av1_g_0042b860;
extern s32 av1_g_0042c820[2];
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern s32 av1_g_0042c860[2];

#define W_1621c0(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* Squared distance between two points. */
static __inline__ f32 dist2_1621c0(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 d;
    s32 bits;
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_MADDZK(one, d);
    PS2_VU0J_QMFC2(bits, one);
    PS2_FPU_MTC1(r, bits);
    return r;
}

/* Difference of two angles; a wild value counts as zero. */
static __inline__ f32 angle_sub_1621c0(f32 a, f32 b) {
    f32 d = a - b;
    if (1000.0f < d || d < -1000.0f) {
        d = 0.0f;
    }
    return d;
}

/* Wraps an angle into -pi..pi. */
static __inline__ f32 wrap_1621c0(f32 x) {
    while (x < -av1_g_0042b840) {
        x += av1_g_0042b844;
    }
    while (av1_g_0042b840 < x) {
        x -= av1_g_0042b844;
    }
    return x;
}

typedef struct {
    s32 flags;     /* 0x0 */
    u8 pad04[0x264];
    s32 state;     /* 0x268 */
} Target_1621c0;
#define TARGET(p) ((Target_1621c0 *)PS2_PTR(p))

/* A class id and the flag bits that hold it. */
typedef struct {
    s32 id;
    s32 mask;
} Kind_1621c0;

static __inline__ s32 kind_is_1621c0(s32 o, const void *k) {
    const Kind_1621c0 *kd = (const Kind_1621c0 *)k;
    return (TARGET(o)->flags & kd->mask) == kd->id;
}

/* Classifies the target the reader points at; result 1 = in view, 4 = out of range/view,
 * 5 = flagged, 2 = special state, 0 = nothing. */
void func_001621C0(s32 rd, s32 ctx) {
    s32 result = 0;
    s32 src = av1_fn_002be098(rd, ctx);
    s32 obj = av1_fn_002be098(rd, ctx);
    s32 self;
    s32 hit;

    if (!kind_is_1621c0(obj, av1_g_0042c860)) {
        goto other;
    }
    self = W_1621c0(rd, 0xc8);
    av1_fn_0032ba48(src, &hit, 0, 0, 0, 0, 0, 0);
    switch (W_1621c0(W_1621c0(hit, 0), 0)) {
    case 0:
    case 52: {
        ps2_u128 a;
        ps2_u128 b;
        ps2_u128 e;
        ps2_u128 q;
        ps2_u128 q2;
        s32 xb;
        f32 dx;
        f32 dz;
        f32 yaw;
        f32 ang;
        f32 diff;
        f32 lim;
        a = PS2_LQ(PS2_PTR(obj + 0x40));
        b = PS2_LQ(PS2_PTR(self + 0x40));
        result = 4;
        if (!(dist2_1621c0(a, b) < 49.0f)) {
            goto out;
        }
        PS2_VU0J_VBC(sub, z, z, e, a, b);
        PS2_VU0J_QMFC2(q, e);
        PS2_VU0J_VBCK(sub, x, x, e, a, b);
        PS2_VU0J_QMFC2(xb, e);
        dx = ((union { s32 i; f32 f; }){xb}).f;
        PS2_MMI_PEXTUW_Z_W2(xb, q);
        PS2_FPU_MTC1(dz, xb);
        ang = av1_fn_0037cdc8(dx, dz);
        q2 = *(ps2_u128 *)PS2_PTR(self + 0x2c0);
        PS2_MMI_PROT3W_W1_NV(yaw, q2);
        diff = angle_sub_1621c0(ang, yaw);
        lim = av1_g_0042b860;
        diff = wrap_1621c0(diff);
        PS2_FPU_ABS_S(diff, diff);
        if (!(diff < lim * 45.0f)) {
            goto out;
        }
    }
        /* fall through - in range and in view */
    /* every other kind up to 51 is listed so that the switch stays a jump table */
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    default:
        result = 1;
        break;
    case 4:
        result = 5;
        if (W_1621c0(W_1621c0(self, 0xa4), 0x104) & 3) {
            result = 0;
        }
        break;
    case 5:
    case 12:
        break;
    }
    goto out;
other:
    if (kind_is_1621c0(obj, av1_g_0042c820)) {
        result = 2;
        if (TARGET(obj)->state != 2) {
            result = 0;
        }
    }
out:
    av1_fn_002bdf98(rd, ctx, result);
}
