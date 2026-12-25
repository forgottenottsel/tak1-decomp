#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_fn_001c3850(s32, s32, u8 *);
extern s32 av1_fn_001c38e0(s32, s32, u8 *);
extern s32 av1_fn_00287fe0(const char *, s32, f32, f32);
extern void av1_fn_0011de60(s32, s32, s32, s32, s32);
extern void av1_fn_0011dc30(s32, s32, s32, s32, s32);
extern const char av1_g_00421120[]; /* "menu_left" */
extern const char av1_g_00421130[];
extern s32 av1_g_003e3468[];
extern s32 av1_g_003e3450[];
extern s32 av1_g_0040d0b8[][3]; /* flags, model, texture */
extern s32 av1_g_0040d028[][3];
extern s32 av1_g_0040b014[];

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))
#define U8AT(o, n) (*(u8 *)PS2_PTR((o) + (n)))
#define F32AT(o, n) (*(f32 *)PS2_PTR((o) + (n)))
#define PLAYER(o) S32AT(o, 0x380)

/* Put an item's model and name on display. */
static __inline__ void show_item(s32 self, s32 model, s32 texture, s32 name) {
    av1_fn_0011de60(PLAYER(self), S32AT(PLAYER(self), 0x417c), model, texture, name);
    av1_fn_0011dc30(PLAYER(self), S32AT(PLAYER(self), 0x417c), av1_g_0040b014[0], S32AT(self, 0x60), 1);
    F32AT(self, 0x10) = 5.0f;
}

/* Inventory menu: step the selection by `dir` through the two item rows (weapons, then items), switching rows at the
   ends, play the move sound and show the newly selected item. Returns 1 if anything is selected. */
s32 func_001C3670(s32 self, s32 dir) {
    s32 on_weapons = U8AT(self, 0x348);
    u8 wrapped = 0;
    s32 weapon;
    s32 item;
    if (on_weapons) {
        weapon = av1_fn_001c3850(self, dir, &wrapped);
        if (weapon == 0 || wrapped) {
            U8AT(self, 0x348) = 0;
            item = av1_fn_001c38e0(self, dir, &wrapped);
            if (item != 0) weapon = 0;
        } else {
            item = 0;
        }
    } else {
        item = av1_fn_001c38e0(self, dir, &wrapped);
        if (item == 0 || wrapped) {
            U8AT(self, 0x348) = 1;
            weapon = av1_fn_001c3850(self, dir, &wrapped);
            if (weapon != 0) item = 0;
        } else {
            weapon = 0;
        }
    }
    if (weapon != S32AT(self, 0x330) || item != S32AT(self, 0x334)) {
        if (dir < 0) av1_fn_00287fe0(av1_g_00421120, 0, 0.8f, 0.0f);
        else av1_fn_00287fe0(av1_g_00421130, 0, 0.8f, 0.0f);
    }
    S32AT(self, 0x334) = item;
    S32AT(self, 0x330) = weapon;
    if (item != 0) show_item(self, av1_g_0040d0b8[item][1], av1_g_0040d0b8[item][2], av1_g_003e3468[item]);
    else if (weapon != 0) show_item(self, av1_g_0040d028[weapon][1], av1_g_0040d028[weapon][2], av1_g_003e3450[weapon]);
    return item != 0 || weapon != 0;
}
