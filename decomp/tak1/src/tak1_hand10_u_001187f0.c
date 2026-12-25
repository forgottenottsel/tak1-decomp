#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x44]; s32 slot; u8 pad48[4]; u8 warn; u8 empty[8]; } SaveSlots;
typedef struct { u8 pad0[0x51e0]; s32 slots; } Game;

#define SLOTS ((SaveSlots *)PS2_PTR(((Game *)PS2_PTR(av1_g_00421628))->slots))
#define MIXER ((u8 *)PS2_PTR(av1_g_0042b988))
#define FADER(self) ((self) + 0x185f0)
#define WARNING(self) ((self) + 0x23b30)
#define DIALOG(self) ((self) + 0x3e570)
#define DIALOG_TITLE(self) ((self) + 0x44670)
#define BUTTON_HELP(self) ((self) + 0x44870)

extern f32 av1_fn_0033f728(void);
extern f32 av1_fn_0033f760(void);
extern f32 av1_fn_00341120(void *dialog);
extern s32 av1_fn_00143d18(void *slots);
extern void av1_fn_00335e88(void *help, s32 line, void *text, s32 font, s32 button);
extern void av1_fn_00336040(void *help, f32 size, f32 spacing, f32 z);
extern void av1_fn_003360c8(void *help, s32 a1, f32 size, f32 spacing, f32 z);
extern void av1_fn_003362c0(void *help, s32 a1, f32 x, f32 y);
extern void av1_fn_0033a9f0(void *dialog, s32 a1);
extern void av1_fn_0033aaa8(void *dialog, s32 a1, f32 a2);
extern void av1_fn_0033b0f8(void *fader, s32 a1, f32 seconds);
extern void av1_fn_0033b310(void *dialog, s32 title);
extern void av1_fn_0033b338(void *dialog, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033b358(void *dialog, f32 size, f32 spacing, f32 z);
extern void av1_fn_0033b3b0(void *dialog, s32 on, s32 alpha, s32 x, s32 y);
extern s32 av1_fn_0033b8d0(void *fader);
extern void av1_fn_0033bc00(void *dialog, void *text, s32 id);
extern void av1_fn_0033bdf0(void *dialog, s32 id);
extern void av1_fn_0033bf80(void *dialog, f32 size, f32 spacing, f32 z);
extern void av1_fn_0033bfb8(void *dialog, s32 text);
extern void av1_fn_0033bfd8(void *dialog, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033bff8(void *dialog, f32 size, f32 spacing, f32 z);
extern void av1_fn_0033c050(void *dialog, s32 on, s32 alpha, s32 x, s32 y);
extern void av1_fn_0033c080(void *dialog, f32 left, f32 top, f32 right, f32 bottom);
extern void av1_fn_0033c310(void *dialog, void *callback, void *owner);
extern void av1_fn_0033c328(void *dialog, s32 id);
extern void av1_fn_0033c3e0(void *warning);
extern void av1_fn_0033c630(void *dialog, s32 on);
extern void av1_fn_0033f838(void *dialog, s32 image, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_00340348(void *dialog, f32 x, f32 y);
extern void av1_fn_003404c8(void *dialog, f32 left, f32 top, f32 right, f32 bottom);
extern s32 av1_fn_00343040(void *format, s32 slot);
extern void av1_fn_00345800(void *title, f32 width);
extern void av1_fn_0034df28(void *channel, f32 volume);
extern void av1_fn_0034e128(void *channel);
extern u8 av1_g_001169e0[];
extern u8 av1_g_003f08c8[];
extern u8 av1_g_003f08f8[];
extern u8 av1_g_003f0910[];
extern u8 av1_g_003f0938[];
extern u8 av1_gp_00420c74;
extern u8 av1_g_00420da8[];
extern u8 av1_g_00420db0[];
extern u8 av1_g_00420db8[];
extern u8 av1_g_00420f20[];
extern u8 av1_g_00420f28[];
extern s32 av1_g_00421628;
extern s32 av1_g_0042b988;

static __inline__ s32 is_empty(s32 slot) { return SLOTS->empty[slot] == 0; }
static __inline__ s32 is_used(s32 slot) { return SLOTS->empty[slot] != 0; }

/* Opens the "overwrite?" or "save?" question for the chosen save slot, with its text, buttons and button help. */
void func_001187F0(u8 *self) {
    s32 slot, last;

    av1_gp_00420c74 = 0;
    slot = SLOTS->slot;
    last = av1_fn_00143d18(SLOTS);
    if (!(last + 1 < slot && SLOTS->empty[slot] != 0)) av1_fn_0033b0f8(FADER(self), 0, 0.2f);
    if (SLOTS->warn != 0) av1_fn_0033c3e0(WARNING(self));
    if (SLOTS->empty[slot] == 0) {
        u8 *dialog = DIALOG(self);

        av1_fn_0033f838(dialog, av1_fn_0033b8d0(FADER(self)), 9, 0, 1, 1);
        av1_fn_0033bfb8(dialog, av1_fn_00343040(av1_g_003f08c8, slot + 1));
        av1_fn_0033bff8(dialog, 32.0f, -4.0f, 0.5f);
        av1_fn_0033b310(dialog, av1_fn_00343040(av1_g_003f08f8, slot + 1));
        av1_fn_0033bc00(dialog, av1_g_00420f20, 0x208);
        av1_fn_0033bc00(dialog, av1_g_00420f28, 0x209);
    } else if (last + 1 >= slot) {
        u8 *dialog = DIALOG(self);

        av1_fn_0033f838(dialog, av1_fn_0033b8d0(FADER(self)), 9, 0, 1, 1);
        av1_fn_0033bfb8(dialog, av1_fn_00343040(av1_g_003f0910, slot + 1));
        av1_fn_0033bff8(dialog, 32.0f, -4.0f, 0.5f);
        av1_fn_0033b310(dialog, av1_fn_00343040(av1_g_003f0938, slot + 1));
        av1_fn_0033bc00(dialog, av1_g_00420f20, 0x215);
        av1_fn_0033bc00(dialog, av1_g_00420f28, 0x209);
    }
    if (is_empty(slot) || (last + 1 >= slot && is_used(slot))) {
        u8 *dialog = DIALOG(self);
        u8 *title;
        u8 *help;
        f32 width;

        width = av1_fn_0033f728() * 0.7f;
        av1_fn_00340348(dialog, width, av1_fn_0033f760() * 0.62f);
        av1_fn_0033bfd8(dialog, 1.0f, 0.75f, 0.3f, 1.0f);
        av1_fn_0033c050(dialog, 1, 0xff, 2, 2);
        av1_fn_0033c630(dialog, 1);
        title = DIALOG_TITLE(self);
        av1_fn_00345800(title, av1_fn_00341120(dialog) * 0.9f);
        av1_fn_0033b338(dialog, 0.82f, 0.48f, 0.14f, 1.0f);
        av1_fn_0033b358(dialog, 48.0f, -4.0f, 0.5f);
        av1_fn_0033b3b0(dialog, 1, 0xff, 2, 2);
        av1_fn_0033bf80(dialog, 48.0f, -4.0f, 0.0f);
        av1_fn_003404c8(dialog, 0.0f, 0.0f, 0.0f, 0.0f);
        av1_fn_0033c328(dialog, 0x209);
        av1_fn_0033aaa8(dialog, 0, 0.75f);
        av1_fn_0033a9f0(dialog, 1);
        av1_fn_0033bdf0(dialog, 0x209);
        av1_fn_0033c310(dialog, av1_g_001169e0, self);
        av1_fn_0033c080(dialog, 8.0f, 8.0f, 0.0f, 48.0f);
        help = BUTTON_HELP(self);
        av1_fn_00335e88(help, 0, av1_g_00420da8, av1_fn_0033b8d0(FADER(self)), 0x1e);
        av1_fn_00335e88(help, 1, av1_g_00420db0, av1_fn_0033b8d0(FADER(self)), 0x17);
        av1_fn_00335e88(help, 2, av1_g_00420db8, av1_fn_0033b8d0(FADER(self)), 0x16);
        av1_fn_00336040(help, 32.0f, -4.0f, 0.0f);
        av1_fn_003362c0(help, 0, 0.8f, 0.8f);
        av1_fn_003360c8(help, 0, 40.0f, -4.0f, 0.0f);
        av1_fn_0034df28(MIXER + 0xc8, 0.0f);
        av1_fn_0034e128(MIXER + 0xc8);
    }
}
