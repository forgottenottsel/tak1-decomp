#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0033f838(s32 sprite, s32 texture, s32 u0, s32 v0, s32 u1, s32 v1);
extern void av1_fn_00340328(s32 item);
extern void av1_fn_00340318(s32 item, f32 w, f32 h);
extern void av1_fn_003402e0(s32 item, f32 ax, f32 ay);
extern void av1_fn_00340270(s32 item, f32 x, f32 y);
extern void av1_fn_003403f0(s32 item, s32 depth);
extern void av1_fn_00343d20(s32 text, const char *s);
extern void av1_fn_003457c8(s32 text, f32 spacing);
extern void av1_fn_00345770(s32 text, f32 size);
extern void av1_fn_00340fb0(s32 item, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_00340e98(s32 item);
extern const char av1_g_003f1c78[]; /* "shell\titlescr.dbl" */
extern const char av1_g_003f1c90[]; /* "Press START button" */
extern s32 av1_g_00421f38;

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VTBL(obj) S32AT(obj, 0x1a0)
#define VDELTA(obj, slot) (*(s16 *)PS2_PTR(VTBL(obj) + (slot)))
#define VFN(obj, slot) S32AT(VTBL(obj), (slot) + 4)
#define LOAD_FILE(obj, name) PS2_CALLFN(void, (s32, const char *), VFN(obj, 0x330))((obj) + VDELTA(obj, 0x330), name)
#define TEXTURE(obj) PS2_CALLFN(s32, (s32), VFN(obj, 0x340))((obj) + VDELTA(obj, 0x340))

/* Builds the title screen: two mirrored halves of the logo and the blinking "Press START button" text. */
void func_0012DD00(s32 self) {
    s32 left = self + 0x15f0;
    s32 right = self + 0x17a0;
    s32 text = self + 0x1b50;

    LOAD_FILE(self, av1_g_003f1c78);
    av1_fn_0033f838(left, TEXTURE(self), 0, 0, 1, 1);
    av1_fn_0033f838(right, TEXTURE(self), 1, 0, 1, 1);
    av1_fn_00340328(left);
    av1_fn_00340328(right);
    av1_fn_00340318(left, 1.2f, 1.2f);
    av1_fn_00340318(right, 1.2f, 1.2f);
    av1_fn_003402e0(left, 0.5f, 0.5f);
    av1_fn_003402e0(right, 0.5f, 0.5f);
    av1_fn_00340270(left, 0.5f, 0.4f);
    av1_fn_00340270(right, 0.5f, 0.58f);
    av1_fn_003403f0(left, 0x7000);
    av1_fn_003403f0(right, 0x6000);

    av1_fn_00343d20(text, av1_g_003f1c90);
    av1_fn_003457c8(text, -4.0f);
    av1_fn_00340270(text, 0.5f, 0.85f);
    av1_fn_003402e0(text, 0.5f, 0.5f);
    av1_fn_00345770(text, 32.0f);
    av1_fn_003403f0(text, 0x4000);
    av1_fn_00340fb0(text, 1, 0xff, 2, 2);
    av1_fn_00340e98(text);

    S32AT(S32AT(av1_g_00421f38, 0x21c), 0x20) = 1;
}
