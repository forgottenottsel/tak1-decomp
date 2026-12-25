#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 p0[0x388]; s16 d388; s16 p1; s32 prepare; s16 d390; s16 p2; s32 message; u8 p3[0x100]; s16 d498; s16 p4; s32 fail; } MenuVtbl;
typedef struct { u8 p0[0x1a0]; s32 vt; u8 p1[0xc]; u8 dialog[0x6880]; u8 menu[4]; } SaveMenu;
typedef struct { u8 p0[0x10]; s16 delta; s16 p1; s32 status; } CardVtbl;
typedef struct { u8 p0[8]; s32 vt; } Card;
typedef struct { u8 p0[0x44]; s32 current; u8 p1[5]; u8 empty[4]; } SaveSlots;
typedef struct { u8 p0[0xb0]; u8 autosaved; u8 p1[0x4b]; u8 busy; u8 p2[0x50e3]; s32 slots; } Game;
typedef struct { u8 p0[0xc]; u32 ms; } FrameClock;
extern s32 av1_g_00421628;
extern s32 av1_g_00421f38;
extern s32 av1_g_0042a8f8;
extern s32 av1_g_0042b988;
extern u8 av1_g_003f0258[];
extern u8 av1_g_003f0858[];
extern u8 av1_g_003f0878[];
extern u8 av1_g_003f0890[];
extern u8 av1_g_003f08b0[];
extern u8 av1_g_00420b48[];
extern u8 av1_g_00421080[];
extern u8 av1_g_0043f9a0[];
extern void av1_fn_00138a88(void *self, s32 a1, u8 a2, u8 a3);
extern s32 av1_fn_00141180(void *slots);
extern void av1_fn_00143928(void *slots, s32 slot);
extern s32 av1_fn_00143c50(void *slots, s32 slot);
extern void av1_fn_0021f800(void *a0);
extern void av1_fn_0021f8a0(f32 seconds);
extern void av1_fn_0033b0f8(void *self, f32 seconds, s32 a1);
extern f32 av1_fn_0033f728(void);
extern f32 av1_fn_0033f760(void);
extern void av1_fn_00340348(void *self, f32 x, f32 y);
extern void av1_fn_0034df28(void *self, f32 a);
extern void av1_fn_0034e128(void *self);
static __inline__ Game *game(void) { return (Game *)PS2_PTR(av1_g_00421628); }
static __inline__ SaveSlots *save_slots(void) { return (SaveSlots *)PS2_PTR(game()->slots); }
static __inline__ s32 card_status(void) {
    Card *card = (Card *)PS2_PTR(av1_g_0042a8f8);
    return PS2_CALLFN(s32, (void *self, s32 port), ((const CardVtbl *)PS2_PTR(card->vt))->status)((u8 *)card + ((const CardVtbl *)PS2_PTR(card->vt))->delta, 0);
}
static __inline__ s32 slot_status(void) { return av1_fn_00143c50(save_slots(), save_slots()->current); }
static __inline__ f32 frame_seconds(void) { const FrameClock *clock = (const FrameClock *)(const void *)av1_g_0043f9a0; return clock->ms * 0.001f; }
static __inline__ void show_message(SaveMenu *self, const void *title, const void *text) { PS2_CALLFN(void, (void *self, const void *title, const void *text), ((const MenuVtbl *)PS2_PTR(self->vt))->message)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->d390, title, text); }
static __inline__ s32 write_save(void) {
    av1_fn_00143928(save_slots(), save_slots()->current);
    return av1_fn_00141180(save_slots());
}

/* Saves the game (with the full dialog, or silently for an autosave) and reports the result. */
void func_001181B8(SaveMenu *self) {
    f32 timer;
    switch (save_slots()->current + 0x210) {
    case 0x210:
        save_slots()->current = 0;
        break;
    case 0x211:
        save_slots()->current = 1;
        break;
    case 0x212:
        save_slots()->current = 2;
        break;
    }
    game()->busy = 1;
    if (*(u8 *)PS2_PTR(av1_g_00421f38 + 0x38d4) == 0) {
        u8 *dialog;
        s32 error;
        u8 *menu = self->menu;
        timer = 1.5f;
        dialog = self->dialog;
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->prepare)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->d388);
        error = card_status();
        while (timer > 0.0f && error == 0) {
            av1_fn_0021f800(0);
            timer -= frame_seconds();
            error = card_status();
        }
        av1_fn_0033b0f8(menu, 0.2f, 0);
        if (error == 0) error = slot_status();
        if (error == 0) {
            timer = 1.5f;
            show_message(self, av1_g_00421080, av1_g_003f0258);
            error = slot_status();
            while (timer > 0.0f && error == 0) {
                av1_fn_0021f800(0);
                timer -= frame_seconds();
                error = slot_status();
            }
            if (error == 0) {
                error = write_save();
                if (error == 0) save_slots()->empty[save_slots()->current] = 0;
                if (error == 6) error = card_status();
            }
        }
        game()->busy = 0;
        av1_fn_0033b0f8(dialog, 0.2f, 0);
        av1_fn_0033b0f8(menu, 0.2f, 0);
        if (error != 0) {
            PS2_CALLFN(void, (void *self, s32 error), ((const MenuVtbl *)PS2_PTR(self->vt))->fail)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->d498, error);
        } else {
            av1_fn_0034df28((u8 *)PS2_PTR(av1_g_0042b988) + 0xc8, 0.0f);
            av1_fn_0034e128((u8 *)PS2_PTR(av1_g_0042b988) + 0xc8);
            show_message(self, av1_g_003f0878, av1_g_003f0890);
            {
                f32 x = av1_fn_0033f728() * 0.5f;
                f32 y = av1_fn_0033f760() * 0.33f;
                av1_fn_00340348(dialog, x, y);
            }
            game()->busy = 1;
            av1_fn_0021f8a0(3.0f);
            av1_fn_0033b0f8(dialog, 0.2f, 0);
            *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00421f38 + 0x38d8) + 0x77add) = 0;
            av1_fn_00138a88(PS2_PTR(av1_g_00421f38), 1, 1, 1);
            game()->busy = 0;
        }
    } else {
        s32 error;
        timer = 1.0f;
        error = card_status();
        while (timer > 0.0f && error == 0) {
            av1_fn_0021f800(0);
            timer -= frame_seconds();
            error = card_status();
        }
        if (error == 0) {
            error = write_save();
            save_slots()->empty[save_slots()->current] = 0;
        }
        game()->busy = 0;
        if (error != 0) {
            show_message(self, av1_g_00420b48, av1_g_003f0858);
            game()->autosaved = 0;
        } else {
            show_message(self, av1_g_00420b48, av1_g_003f08b0);
            game()->autosaved = 1;
            av1_fn_0021f8a0(3.0f);
            av1_fn_0033b0f8(self->dialog, 0.2f, 0);
            *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00421f38 + 0x38d8) + 0x77add) = 0;
        }
    }
}
