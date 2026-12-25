#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001005a0(void *spin, s32 axis, f32 amount);
extern s32 av1_fn_001c19a0(s32 self, u16 anim, s32 a2, s32 a3, s32 t0, s32 use_filter);
extern ps2_u128 av1_fn_001cdeb8(s32 self, s32 a1);
extern void av1_fn_001d28a0(s32 self, f32 amount);
extern s32 av1_fn_001c44f0(s32 inventory, s32 id, s32 mask, s32 delta);
extern void av1_fn_00288208(u8 *name, s32 owner, f32 volume, f32 delay, s32 flags);
extern s32 av1_fn_002c3028(s32 self, u8 *name, s32 a2, f32 volume);
extern s32 av1_g_00420070;
extern s32 av1_g_00420074;
extern s32 av1_g_00420078;
extern s32 av1_g_0042007c;
extern s32 av1_g_00420080;
extern s32 av1_g_00420084;
extern s32 av1_g_0042008c;
extern s32 av1_g_00420090;
extern s32 av1_g_00420094;
extern f32 av1_gp_00426190;
extern f32 av1_gp_00426194;
extern f32 av1_gp_00426198;
extern u8 av1_g_004261a0[];
extern u8 av1_g_003fc8a8[];

/* What one animation frame asks for: event bits, animation to start, health, speed scale, item count. */
typedef struct {
    s32 events;
    s32 anim;
    s32 heal;
    f32 speed;
    s32 items;
} FrameEvent;

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))
#define F32AT(p, off) (*(f32 *)PS2_PTR((p) + (off)))
#define U8AT(p, off) (*(u8 *)PS2_PTR((p) + (off)))
#define SPIN(self) PS2_PTR((self) + 0x1050)

/* Length of a vector (x, y, z), returned as float bits. */
static __inline__ s32 vec_len(const ps2_u128 *v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    PS2_VU0J_V3(mul, xyzw, d, *v, *v);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_ONE(one);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

/* Applies the events of an animation frame to the player: spins, a new animation, healing, a push,
 * collected items and sounds. `dt` scales the spins. */
void func_001CC600(s32 self, FrameEvent *ev, f32 dt) {
    s32 events = ev->events;

    if (events & av1_g_00420070) av1_fn_001005a0(SPIN(self), 0, av1_gp_00426194 * dt);
    if (events & av1_g_0042007c) av1_fn_001005a0(SPIN(self), 0, -av1_gp_00426194 * dt);
    if (events & av1_g_00420074) av1_fn_001005a0(SPIN(self), 1, av1_gp_00426190 * dt);
    if (events & av1_g_00420080) av1_fn_001005a0(SPIN(self), 1, -av1_gp_00426190 * dt);
    if (U8AT(self, 0xfec) != 0) {
        if (events & av1_g_00420078) av1_fn_001005a0(SPIN(self), 2, av1_gp_00426198 * dt);
        if (events & av1_g_00420084) av1_fn_001005a0(SPIN(self), 2, -av1_gp_00426198 * dt);
    }

    if (ev->anim != 0) av1_fn_001c19a0(S32AT(self, 0), (u16)ev->anim, 0, 0, 0, 1);

    if (ev->heal != 0) {
        F32AT(self, 0x100c) += (f32)ev->heal / (f32)S32AT(self, 0x1014);
        if (F32AT(self, 0x100c) > 1.0f) F32AT(self, 0x100c) = 1.0f;
    }

    if (ev->events & av1_g_0042008c) {
        f32 speed = ev->speed;
        ps2_u128 vel = av1_fn_001cdeb8(self, 0);
        f32 len;
        f32 ratio;
        PS2_FPU_MTC1(len, vec_len(&vel));
        ratio = len / F32AT(self, 0xfd0);
        if (ratio > 1.0f) ratio = 1.0f;
        if (ratio < 0.1f) ratio = 0.1f;
        ratio *= 4.0f;
        av1_fn_001d28a0(self, speed * ratio);
    }

    if (ev->items != 0 && !(ev->events & av1_g_0042008c)) {
        av1_fn_001c44f0(S32AT(S32AT(self, 0), 0x3e48), 6, 0, ev->items);
        S32AT(self, 0x10a4) = S32AT(S32AT(S32AT(self, 0), 0x3e48), 0x60);
    }

    if (ev->events & av1_g_00420090) av1_fn_00288208(av1_g_004261a0, S32AT(self, 0), 1.0f, 0.0f, 0);
    if (ev->events & av1_g_00420094) av1_fn_002c3028(S32AT(self, 0) + 0x4338, av1_g_003fc8a8, 1, 1.0f);
}
