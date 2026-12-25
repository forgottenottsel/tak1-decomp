#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s16 adjust;
    s16 pad02;
    s32 function;
} Method;

typedef struct {
    Method methods[8];
} Class;

typedef struct {
    s32 class_;
} Pads;

typedef struct {
    u8 pad00[0x10];
    s32 pad;
} Player;

typedef struct {
    u8 pad00[0x13];
    u8 strafing;
    u8 pad14[0x18];
    f32 look_x;
    f32 look_y;
    f32 move_x;
    f32 move_y;
    u8 pad3c[0x30];
    u8 active;
} Pad;

extern s32 av1_g_0042a8fc;
extern f32 av1_fn_0037d440(f32 x, f32 y);

static __inline__ f32 pad_look_x(const Pad *pad) { return pad->active ? pad->look_x : 0.0f; }
static __inline__ f32 pad_look_y(const Pad *pad) { return pad->active ? pad->look_y : 0.0f; }
static __inline__ f32 pad_move_x(const Pad *pad) { return pad->active ? pad->move_x : 0.0f; }
static __inline__ f32 pad_move_y(const Pad *pad) { return pad->active ? pad->move_y : 0.0f; }

/* Bends a stick value so that small movements stay fine. */
static __inline__ f32 curve(f32 x) { return av1_fn_0037d440(x, 2.0f); }
static __inline__ s32 pads_get(s32 self, s32 index) {
    const Method *get = &((const Class *)PS2_PTR(((const Pads *)PS2_PTR(self))->class_))->methods[5];

    return PS2_CALLFN(s32, (s32, s32), get->function)(self + get->adjust, index);
}

/* Reads the player's sticks: walking speed, turning or side step, and where to look. */
void func_00228578(const Player *player, f32 *walk, f32 *turn, f32 *side, f32 *look_y, f32 *look_x) {
    const Pad *pad = (const Pad *)PS2_PTR(pads_get(av1_g_0042a8fc, player->pad));

    *walk = curve(pad_move_y(pad) * 0.8f);
    *walk = pad_move_y(pad) < 0.0f ? -*walk : *walk;
    *turn = curve(pad_move_x(pad) * 0.8f);
    *turn = pad_move_x(pad) >= 0.0f ? -*turn : *turn;
    *look_y = pad_look_y(pad);
    *look_x = -pad_look_x(pad);
    if (pad->strafing) {
        *side = *walk;
        *walk = 0.0f;
    } else {
        *side = 0.0f;
    }
}
