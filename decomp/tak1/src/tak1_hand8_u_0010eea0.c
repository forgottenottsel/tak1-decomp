#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0033fcd8(s32 self);
extern s32 av1_fn_003404c8(s32 self, f32 r, f32 g, f32 b, f32 a);
extern s32 av1_fn_00343040(const char *fmt, ...);
extern s32 av1_fn_00343d20(s32 self, s32 text);
extern void av1_fn_00343d40(s32 self);
extern s32 av1_fn_003811d0(s32 a, const char *b);
extern const char av1_g_003ef920[];
extern const char av1_g_00420c68[]; /* "Dualshock 2" */
extern s32 av1_g_0042a8fc;

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))
#define S16AT(p, off) (*(s16 *)PS2_PTR((p) + (off)))
#define F32AT(p, off) (*(f32 *)PS2_PTR((p) + (off)))

/* The input manager's pad number `port`. */
static __inline__ s32 get_pad(s32 port) {
    s32 input = av1_g_0042a8fc;
    s32 vt = S32AT(input, 0);
    return PS2_CALLFN(s32, (s32, s32), S32AT(vt, 0x2c))(input + S16AT(vt, 0x28), port);
}

/* Virtual call without arguments on an object with its vtable at 0x70. */
static __inline__ s32 pad_call(s32 pad, s32 slot) {
    s32 vt = S32AT(pad, 0x70);
    return PS2_CALLFN(s32, (s32), S32AT(vt, slot + 4))(pad + S16AT(vt, slot));
}

/* Shows the controller message while its timer runs, unless the connected pad is a Dualshock 2;
 * otherwise closes it. */
s32 func_0010EEA0(s32 self) {
    if ((pad_call(get_pad(0), 0x20) != 0 && av1_fn_003811d0(pad_call(get_pad(0), 0x10), av1_g_00420c68) == 0)
        || F32AT(self, 0xfa4) <= 0.0f) {
        av1_fn_00343d40(self + 0x20);
        S32AT(self, 0xfa0) = 2;
    } else {
        s32 text = self + 0x20;
        av1_fn_003404c8(text, 1.0f, 1.0f, 1.0f, 1.0f);
        av1_fn_00343d20(text, av1_fn_00343040(av1_g_003ef920, 1));
        av1_fn_0033fcd8(text);
    }
    return 1;
}
