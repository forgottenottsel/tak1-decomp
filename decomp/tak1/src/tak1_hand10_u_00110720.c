#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 p0[0x320]; s16 delta; s16 p1; s32 fn; } ItemVtbl;
typedef struct { u8 p0[0x1a0]; s32 vt; u8 p1[0x3bc]; u8 icon[0x170]; s32 icon_panel; u8 p2[0x3c]; u8 label[0x170]; s32 panel; u8 p3[0x3c]; u8 fx[4]; } MenuItem;
extern s32 av1_fn_0010fff8(void *list, s32 a1);
extern void av1_fn_00334750(f32 a, f32 b, void *self);
extern void av1_fn_00334980(void *self);
extern void av1_fn_00334b58(void *self, s32 enable);
extern void av1_fn_00334bb8(void *self, s32 a1);
extern s32 av1_fn_0033f6d8(const void *self);
extern void av1_fn_0033f990(void *self);
extern void av1_fn_00340ea8(void *self);
extern void av1_fn_00340fc8(void *self, s32 a1);
extern s32 av1_g_00421628;

static __inline__ s32 current_level(void) { return *(s32 *)PS2_PTR(av1_g_00421628 + 0xac); }

/* Starts the staggered slide-in and fade-in animations of every item in the menu. */
void func_00110720(u8 *menu) {
    s32 i;
    s32 count = av1_fn_0033f6d8(menu + 0x10);
    MenuItem *item = (MenuItem *)PS2_PTR(av1_fn_0010fff8(menu + 0x10, 0));
    for (i = 0; i < count; i++) {
        av1_fn_0033f990(item->fx);
        if (item->panel == 0) av1_fn_00340fc8(item->label, 0);
        if (current_level() == 0 || current_level() < 0 || current_level() >= 7) {
            f32 t;
            av1_fn_00334980(((u8 *)PS2_PTR(item->panel)) + 0x1b4);
            av1_fn_00334b58(((u8 *)PS2_PTR(item->panel)) + 0x1b4, 1);
            t = i * 0.2f;
            av1_fn_00334750(t, i * 40.0f + 400.0f, ((u8 *)PS2_PTR(item->panel)) + 0x1b4);
            av1_fn_00334750(t + 1.0f, 0.0f, ((u8 *)PS2_PTR(item->panel)) + 0x1b4);
            av1_fn_00334bb8(((u8 *)PS2_PTR(item->panel)) + 0x1b4, 0);
            av1_fn_00334980(((u8 *)PS2_PTR(item->panel)) + 0x304);
            av1_fn_00334b58(((u8 *)PS2_PTR(item->panel)) + 0x304, 1);
            av1_fn_00334750(t, 0.0f, ((u8 *)PS2_PTR(item->panel)) + 0x304);
            av1_fn_00334750(t + 1.0f, 1.0f, ((u8 *)PS2_PTR(item->panel)) + 0x304);
            av1_fn_00334bb8(((u8 *)PS2_PTR(item->panel)) + 0x304, 0);
            av1_fn_00340fc8(item->icon, 0);
            av1_fn_00334980(((u8 *)PS2_PTR(item->icon_panel)) + 0x304);
            av1_fn_00334750(0.0f, 0.0f, ((u8 *)PS2_PTR(item->icon_panel)) + 0x304);
            av1_fn_00334750(t + 1.0f, 1.0f, ((u8 *)PS2_PTR(item->icon_panel)) + 0x304);
            av1_fn_00334bb8(((u8 *)PS2_PTR(item->icon_panel)) + 0x304, 0);
        } else {
            f32 t;
            av1_fn_00334980(((u8 *)PS2_PTR(item->panel)) + 0x304);
            av1_fn_00334b58(((u8 *)PS2_PTR(item->panel)) + 0x304, 1);
            t = i * 0.2f;
            av1_fn_00334750(t, 0.0f, ((u8 *)PS2_PTR(item->panel)) + 0x304);
            av1_fn_00334750(t + 1.0f, 1.0f, ((u8 *)PS2_PTR(item->panel)) + 0x304);
            av1_fn_00334bb8(((u8 *)PS2_PTR(item->panel)) + 0x304, 0);
        }
        item = (MenuItem *)PS2_PTR(PS2_CALLFN(s32, (void *self), ((const ItemVtbl *)PS2_PTR(item->vt))->fn)((u8 *)item + ((const ItemVtbl *)PS2_PTR(item->vt))->delta));
    }
    av1_fn_00340ea8(menu + 0x1d0);
}
