#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 script, s32 ctx);
extern s32 av1_fn_001f19c0(s32 state);
extern void av1_fn_002bdf98(s32 script, s32 ctx, s32 value);
extern s32 av1_g_0042c820[2]; /* flag value and mask */
extern s32 av1_g_0042c850[2]; /* flag value and mask */
extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 pi */
extern f32 av1_g_0042b860; /* degrees to radians */

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
/* The object's flag word matches a {value, mask} pair. */
#define HAS_FLAGS(o, kind) ((S32_AT(o, 0) & (kind)[1]) == (kind)[0])
#define VCALL(o, vt, off) \
    PS2_CALLFN(s32, (s32), S32_AT(S32_AT(o, vt), (off) + 4))((o) + *(s16 *)PS2_PTR(S32_AT(o, vt) + (off)))
#define VCALL_VOID(o, vt, off) \
    PS2_CALLFN(void, (s32), S32_AT(S32_AT(o, vt), (off) + 4))((o) + *(s16 *)PS2_PTR(S32_AT(o, vt) + (off)))
#define STATE(states, actor) S32_AT((states) + (S32_AT(actor, 0x32c) << 2), 0)

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) {
        a = 0.0f;
    }
    while (a < -av1_g_0042b840) {
        a += av1_g_0042b844;
    }
    while (av1_g_0042b840 < a) {
        a -= av1_g_0042b844;
    }
    return a;
}

static __inline__ f32 to_radians(f32 degrees) {
    return av1_g_0042b860 * degrees;
}

/* Heading of an object's marker (angle in the y lane at +0x2c0) turned by `offset`. */
static __inline__ f32 heading(s32 obj, f32 offset) {
    ps2_u128 v;
    s32 bits;
    f32 r;
    PS2_VU0J_QMTC2(v, offset);
    PS2_VU0J_VBC(add, y, x, v, v, PS2_LQ(PS2_PTR(obj + 0x2c0)));
    PS2_VU0J_QMFC2(bits, v);
    PS2_FPU_MTC1(r, bits);
    return r;
}

/* Script condition: may the actor use the target? Lets go of a carried target when needed; for the actor itself, true when it
 * faces more than 45 degrees away from the marker's side. */
void func_0017FE18(s32 script, s32 ctx) {
    s32 actor = av1_fn_002be098(script, ctx);
    s32 target = av1_fn_002be098(script, ctx);
    s32 marker = av1_fn_002be098(script, ctx);

    if (S32_AT(actor, 0x32c) == 9) {
        s32 states = actor + 0x42c;
        if (av1_fn_001f19c0(S32_AT(actor, 0x450)) == 3) {
            if (S32_AT(VCALL(STATE(states, actor), 4, 0x50), 0xdc) & 8) {
                if (S32_AT(actor, 0x4328) == target) {
                    av1_fn_002bdf98(script, ctx, 1);
                    return;
                }
            } else {
                if (actor == target) {
                    av1_fn_002bdf98(script, ctx, 1);
                    return;
                }
                if (S32_AT(actor, 0x4328) == target && HAS_FLAGS(target, av1_g_0042c820)) {
                    ps2_u128 zero;
                    PS2_MMI_ZERO_NV(zero);
                    if (HAS_FLAGS(target, av1_g_0042c850)) {
                        PS2_SQ(PS2_PTR(target + 0x80), zero);
                        VCALL_VOID(target, 0x30, 0xa8);
                        VCALL_VOID(target, 0x30, 0x90);
                        *(u32 *)PS2_PTR(VCALL(STATE(states, actor), 4, 0x50) + 0xdc) &= 0xffffffefU;
                    }
                }
            }
        }
    }
    if (actor == target) {
        f32 diff = wrap_angle(heading(marker, to_radians(-90.0f)) - F32_AT(actor, 0x384));
        if (__builtin_fabsf(diff) > to_radians(45.0f)) {
            av1_fn_002bdf98(script, ctx, 1);
        } else {
            av1_fn_002bdf98(script, ctx, 0);
        }
    } else {
        av1_fn_002bdf98(script, ctx, 0);
    }
}
