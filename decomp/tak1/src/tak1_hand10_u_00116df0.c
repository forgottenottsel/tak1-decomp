#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00421628;
extern s32 av1_g_00421f38;
extern u8 av1_g_003f03c8[];
extern u8 av1_g_003f0438[];
extern u8 av1_g_003f0490[];
extern u8 av1_g_003f0560[];
extern u8 av1_g_003f0578[];
extern u8 av1_g_003f05d8[];
extern u8 av1_g_00420ca0[];
extern u8 av1_g_00420f10[];
extern u8 av1_g_00420f20[];
extern u8 av1_g_00420f28[];
extern u8 av1_g_00420fc8[];
extern u8 av1_g_00420fd8[];
extern u8 av1_g_00420fe8[];
extern void av1_fn_00119f30(void *self, s32 state);
extern s32 av1_fn_00143df0(s32 slots, s32 i);
extern void av1_fn_0033b310(void *self, const void *title);
extern void av1_fn_0033bc00(void *self, const void *label, u32 key);
extern void av1_fn_0033bd40(void *self);
extern s32 av1_fn_0033bfb8(void *self, const void *text);
extern void av1_fn_0033c328(void *self, s32 key);
extern void av1_fn_0033c630(void *self, s32 on);
extern void *av1_fn_00343040(const char *fmt, ...);
extern s32 av1_fn_003463b8(void *self);
static __inline__ s32 save_slots(void) { return *(s32 *)PS2_PTR(av1_g_00421628 + 0x51e0); }
static __inline__ s32 have_game(void) { return *(u8 *)PS2_PTR(av1_g_00421f38 + 0x38d5); }
static __inline__ u8 *message_box(u8 *self) { return self + 0xd2b0; }

/* Builds the save/load message dialog for the given state. */
void func_00116DF0(u8 *self, s32 state) {
    s32 current = av1_fn_00143df0(save_slots(), *(s32 *)PS2_PTR(save_slots() + 0x44));
    s32 total = av1_fn_00143df0(save_slots(), 0) + av1_fn_00143df0(save_slots(), 1) + av1_fn_00143df0(save_slots(), 2);
    av1_fn_00119f30(self, state);
    switch (state) {
    case 2:
        av1_fn_0033bd40(message_box(self));
        av1_fn_0033c630(message_box(self), 1);
        av1_fn_0033b310(message_box(self), av1_g_00420fc8);
        av1_fn_0033bfb8(message_box(self), av1_g_003f03c8);
        av1_fn_0033bc00(message_box(self), av1_g_00420fd8, 0x80000002);
        av1_fn_0033bc00(message_box(self), av1_g_00420fe8, 0x201);
        av1_fn_0033c328(message_box(self), 0x201);
        break;
    case 1:
    case 8:
        if (have_game() == 0) {
            av1_fn_0033bd40(message_box(self));
            av1_fn_0033c630(message_box(self), 1);
            av1_fn_0033b310(message_box(self), av1_g_00420ca0);
            av1_fn_0033bfb8(message_box(self), av1_g_003f0438);
            av1_fn_0033bc00(message_box(self), av1_g_00420fd8, 0x80000002);
            av1_fn_0033bc00(message_box(self), av1_g_00420fe8, 0x201);
            av1_fn_0033c328(message_box(self), 0x201);
        } else {
            av1_fn_0033bd40(message_box(self));
            av1_fn_0033c630(message_box(self), 1);
            {
                s32 first = av1_fn_00143df0(save_slots(), 0);
                av1_fn_0033bfb8(message_box(self), av1_fn_00343040((const char *)av1_g_003f0490, first, total));
            }
            av1_fn_003463b8(self + 0xd470);
            av1_fn_0033bc00(message_box(self), av1_g_00420f20, 0x128);
            av1_fn_0033bc00(message_box(self), av1_g_00420f28, 0x201);
            av1_fn_0033c328(message_box(self), 0x201);
        }
        break;
    case 3:
        av1_fn_0033bd40(message_box(self));
        av1_fn_0033c630(message_box(self), 1);
        av1_fn_0033b310(message_box(self), av1_g_00420fc8);
        if (have_game() != 0) {
            av1_fn_0033bc00(message_box(self), av1_g_003f0560, 0x128);
        } else {
            av1_fn_0033bc00(message_box(self), av1_g_00420fd8, 0x80000002);
        }
        av1_fn_0033bfb8(message_box(self), av1_g_003f03c8);
        av1_fn_0033bc00(message_box(self), av1_g_00420fe8, 0x201);
        av1_fn_0033c328(message_box(self), 0x201);
        break;
    case 7:
        av1_fn_0033bd40(message_box(self));
        av1_fn_0033c630(message_box(self), 1);
        av1_fn_0033b310(message_box(self), av1_g_00420f10);
        av1_fn_0033bfb8(message_box(self), av1_g_003f0578);
        av1_fn_0033bc00(message_box(self), av1_g_00420fd8, 0x80000002);
        av1_fn_0033bc00(message_box(self), av1_g_00420fe8, 0x201);
        av1_fn_0033c328(message_box(self), 0x201);
        break;
    case 4:
        if (have_game() != 0) {
            av1_fn_0033bd40(message_box(self));
            av1_fn_0033c630(message_box(self), 1);
            av1_fn_0033bfb8(message_box(self), av1_fn_00343040((const char *)av1_g_003f05d8, current, total));
            av1_fn_0033bc00(message_box(self), av1_g_00420f20, 0x128);
            av1_fn_0033bc00(message_box(self), av1_g_00420f28, 0x201);
            av1_fn_0033c328(message_box(self), 0x201);
        }
        break;
    }
}
