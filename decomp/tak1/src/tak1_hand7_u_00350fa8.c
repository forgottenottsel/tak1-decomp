#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00331648(s32 lo, s32 hi);
extern s32 av1_fn_00350058(s32 mgr, s32 voice, ps2_u128 pos);
extern s32 av1_fn_00350158(s32 mgr, s32 voice, f32 v);
extern s32 av1_fn_00350198(s32 mgr, s32 voice, f32 v);
extern s32 av1_fn_003501d8(s32 mgr, s32 voice, f32 v);
extern s32 av1_fn_003507d0(s32 mgr, s32 voice, f32 v);
extern s32 av1_fn_00350810(s32 mgr, s32 voice, f32 v);
extern s32 av1_fn_003508a0(s32 mgr, s32 voice);
extern s32 av1_fn_00350958(s32 mgr, s32 voice);
extern void av1_fn_00355698(s32 voice, s32 how);
extern void av1_fn_002174f0(const char *fmt, ...);
extern const char av1_g_00419c90[];

#define W_350fa8(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F_350fa8(p, o) (*(f32 *)PS2_PTR((p) + (o)))

typedef struct { u8 v; } B1_350fa8;

static __inline__ s32 nonzero_350fa8(s32 v) { return v != 0; }

/* True when the emitter has a random repeat interval. */
static __inline__ u8 repeats_350fa8(s32 e) {
    B1_350fa8 r;
    r.v = 0;
    if (W_350fa8(e, 0x70) != 0) r.v = nonzero_350fa8(W_350fa8(e, 0x74));
    return r.v;
}

/* Starts an emitter's sound and, if it repeats, picks the time of the next one. */
void func_00350FA8(s32 e, s32 mgr, s32 now) {
    if (W_350fa8(e, 0x20) != 0) {
        s32 vt = W_350fa8(e, 0x28);
        PS2_CALLFN(void, (s32), W_350fa8(vt, 0x1c))(e + *(s16 *)PS2_PTR(vt + 0x18));
    }
    {
        s32 vt = W_350fa8(mgr, 0x3c);
        W_350fa8(e, 0x20) = PS2_CALLFN(s32, (s32, s32), W_350fa8(vt, 0x14))(mgr + *(s16 *)PS2_PTR(vt + 0x10), e);
    }
    av1_fn_003507d0(mgr, W_350fa8(e, 0x20), F_350fa8(e, 0x60));
    av1_fn_00350810(mgr, W_350fa8(e, 0x20), F_350fa8(e, 0x64));
    av1_fn_00350158(mgr, W_350fa8(e, 0x20), F_350fa8(e, 0x68));
    av1_fn_00350198(mgr, W_350fa8(e, 0x20), F_350fa8(e, 0x6c));
    av1_fn_00350058(mgr, W_350fa8(e, 0x20), *(ps2_u128 *)PS2_PTR(e + 0x40));
    av1_fn_003501d8(mgr, W_350fa8(e, 0x20), F_350fa8(e, 0x50));
    av1_fn_003508a0(mgr, W_350fa8(e, 0x20));
    if (av1_fn_00350958(mgr, W_350fa8(e, 0x20)) == 0 && !repeats_350fa8(e)) {
        W_350fa8(e, 0x70) = 5000;
        W_350fa8(e, 0x74) = 10000;
        av1_fn_002174f0(av1_g_00419c90, e, 5000, 10000);
    }
    if (av1_fn_00350958(mgr, W_350fa8(e, 0x20)) == 0) {
        if (W_350fa8(e, 0x20) != 0) {
            av1_fn_00355698(W_350fa8(e, 0x20), 3);
        }
        W_350fa8(e, 0x20) = 0;
    }
    if (repeats_350fa8(e)) {
        W_350fa8(e, 0x78) = now + av1_fn_00331648(W_350fa8(e, 0x70), W_350fa8(e, 0x74));
    }
}
