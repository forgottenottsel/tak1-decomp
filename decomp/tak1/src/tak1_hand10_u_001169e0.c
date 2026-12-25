#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad; s32 fn; } VSlot;
typedef struct {
    u8 p0[0x3d0];
    VSlot back;
    VSlot key100;
    VSlot confirm;
    VSlot key202;
    VSlot key203;
    VSlot key204;
    VSlot key205;
    VSlot key214;
    VSlot key206;
    VSlot key207;
    VSlot key208;
    VSlot key209;
    VSlot key215;
    VSlot key216;
    VSlot key217;
    VSlot pick_game;
    VSlot new_game;
} MenuVtbl;
typedef struct { u8 p0[0x1a0]; s32 vt; u8 p1[0xd10c]; u8 message[0xb340]; u8 game_list[4]; } SaveMenu;
typedef struct { u8 p0[0x380]; VSlot close; } PauseVtbl;
typedef struct { u8 p0[0x1a0]; s32 vt; } PauseMenu;
enum { KEY_BACK = -0x7ffffffe };
extern s32 av1_g_00421628;
extern s32 av1_g_00421f38;
extern void av1_fn_00138808(void *self, s32 a1, s32 a2);
extern void av1_fn_0033b0f8(void *self, s32 a1, f32 seconds);
extern s32 av1_fn_0033b3e0(const void *self);

typedef struct { u8 p0[0xec]; s32 mode; } Game;

/* Button callback of the save/load menu: closes the message box and runs the handler of the pressed button. */
void func_001169E0(s32 key, SaveMenu *self) {
    if (self == 0) return;
    av1_fn_0033b0f8(self->message, 0, 0.2f);
    switch (key) {
    case 0x128: {
        PauseMenu *pause = (PauseMenu *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00421f38 + 0x38d8));
        PS2_CALLFN(void, (void *self), ((const PauseVtbl *)PS2_PTR(pause->vt))->close.fn)((u8 *)pause + ((const PauseVtbl *)PS2_PTR(pause->vt))->close.delta);
        ((Game *)PS2_PTR(av1_g_00421628))->mode = 2;
        av1_fn_00138808(PS2_PTR(av1_g_00421f38), -1, 0);
        break;
    }
    case 0x208:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key208.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key208.delta);
        break;
    case 0x209:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key209.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key209.delta);
        break;
    case 0x215:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key215.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key215.delta);
        break;
    case 0x216:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key216.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key216.delta);
        break;
    case 0x217:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key217.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key217.delta);
        break;
    case 0x214:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key214.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key214.delta);
        break;
    case 0x206:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key206.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key206.delta);
        break;
    case 0x207:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key207.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key207.delta);
        break;
    case KEY_BACK:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->back.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->back.delta);
        break;
    case 0x100:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key100.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key100.delta);
        break;
    case 0x201:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->confirm.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->confirm.delta);
        break;
    case 0x202:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key202.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key202.delta);
        break;
    case 0x203:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key203.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key203.delta);
        break;
    case 0x204:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key204.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key204.delta);
        break;
    case 0x205:
        PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->key205.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->key205.delta);
        break;
    }
    if (av1_fn_0033b3e0(self->game_list)) {
        switch (key) {
        case KEY_BACK:
            PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->back.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->back.delta);
            break;
        case 0x210:
        case 0x211:
        case 0x212:
            PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->pick_game.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->pick_game.delta);
            break;
        case 0x213:
            PS2_CALLFN(void, (void *self), ((const MenuVtbl *)PS2_PTR(self->vt))->new_game.fn)((u8 *)self + ((const MenuVtbl *)PS2_PTR(self->vt))->new_game.delta);
            break;
        }
    }
}
