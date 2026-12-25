#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern f32 av1_fn_0033f728(void); /* the screen's width */
extern f32 av1_fn_0033f760(void); /* the screen's height */
extern void av1_fn_00335e88(void *lines, s32 line, const void *text, s32 texture, s32 icon);
extern void av1_fn_0033b8e0(void *list);
extern void av1_fn_0033bc00(void *list, const void *text, s32 id);
extern void av1_fn_0033bf08(void *list, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033bf28(void *list, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033bf48(void *list, f32 x, f32 y);
extern void av1_fn_0033bf60(void *list, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_0033bf80(void *list, f32 size, f32 spacing, f32 a2);
extern void av1_fn_0033bf98(void *list, f32 a1);
extern void av1_fn_0033c080(void *list, f32 left, f32 top, f32 right, f32 bottom);
extern void av1_fn_0033c500(void *list, s32 columns);
extern void av1_fn_0033c510(void *list, f32 gap);
extern void av1_fn_0033c520(void *list, s32 id, s32 texture, s32 icon);
extern void av1_fn_0033c580(void *list, s32 id, f32 width, f32 height);
extern void av1_fn_0033c5d8(void *list, s32 id, f32 x, f32 y);
extern void av1_fn_00340248(void *box, f32 x, f32 y);
extern void av1_fn_003402f0(void *box, f32 x, f32 y);
extern void av1_fn_003403f0(void *box, s32 a1);
extern void av1_fn_003404c8(void *box, f32 r, f32 g, f32 b, f32 a);
extern u8 av1_g_003efe70[]; /* "shell\\gadgets.d..." */
extern u8 av1_g_003f0c18[]; /* "Control Informa..." */
extern u8 av1_g_003f0c30[]; /* "Drift Right In ..." */
extern u8 av1_g_003f0c48[]; /* "Drift Left In A..." */
extern u8 av1_g_003f0c60[]; /* "Switch Camera..." */
extern u8 av1_g_003f0c78[]; /* "Scroll Juju Pow..." */
extern u8 av1_g_00420db8[]; /* "Cancel" */
extern u8 av1_g_00421140[]; /* "Grind" */
extern u8 av1_g_00421148[]; /* "Grab" */
extern u8 av1_g_00421150[]; /* "Jump" */
extern u8 av1_g_00421158[]; /* "Turbo" */
extern u8 av1_g_00421160[]; /* "Use/Aim" */
extern u8 av1_g_00421168[]; /* "Lay/Drop Egg" */
extern u8 av1_g_00421178[]; /* "Jump/Flap" */
extern u8 av1_g_00421188[]; /* "Lay Egg" */
extern u8 av1_g_00421190[]; /* "Hands Up" */
extern u8 av1_g_004211a0[]; /* "Hand Roll" */
extern u8 av1_g_004211b0[]; /* "Disco Pose" */
extern u8 av1_g_004211c0[]; /* "Hand Wave" */
extern u8 av1_g_004211d0[]; /* "Step" */
extern u8 av1_g_004211d8[]; /* "Attack/Action" */
extern u8 av1_g_004211e8[]; /* "Juju" */
extern u8 av1_g_004211f0[]; /* "Toggle Weapon" */
extern u8 av1_g_00421200[]; /* "Shift" */
extern s32 av1_g_00421f38;
}

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_000[0x10];
    Method set_image;
    u8 pad_018[0x68];
    Method set_size;
    u8 pad_088[0x28];
    Method set_anchor;
    u8 pad_0b8[0x48];
    Method set_colour;
    u8 pad_108[0x218];
    Method show;
    Method fade;
    u8 pad_330[0x8];
    Method set_title;
    Method set_title_colour;
    Method set_title_font;
    Method set_title_shadow;
    u8 pad_358[0x8];
    Method open;
    u8 pad_368[0x8];
    Method texture;
    u8 pad_378[0xa8];
    Method set_margins;
} DialogVtbl;

typedef struct {
    u8 pad_00[0x30];
    f32 height;
    u8 pad_34[0xb30c];
} ActionList;

typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0x1c];
    u8 back[0x2f50];
    f32 top;
    u8 pad_3114[0x4c];
    u8 picture[0x31a0];
    u8 hints[0x5040];
    ActionList actions;
} ControlsDialog;

typedef struct {
    u8 pad_000[0x18c];
    s32 dancing;
    u8 pad_190[0x188];
    s32 last_state;
    s32 pad_31c;
    s32 state;
} PlayerState;

typedef struct {
    u8 pad_0000[0x3e48];
    s32 state;
} Player;

typedef struct {
    s32 word_00;
    s32 number;
} Level;

typedef struct {
    u8 pad_000[0x21c];
    s32 level;
    u8 pad_220[0x2c];
    s32 player;
    u8 pad_250[4];
    s32 has_player;
} Session;

enum { ACTION_CIRCLE = 0x117, ACTION_SQUARE, ACTION_CROSS, ACTION_TRIANGLE, ACTION_L1, ACTION_R1, ACTION_L2, ACTION_R2, ACTION_STICK = 0x120 };

static __inline__ const DialogVtbl *vtbl(const ControlsDialog *self) { return (const DialogVtbl *)PS2_PTR(self->vtbl); }

/* The texture with the button icons. */
static __inline__ s32 icons(ControlsDialog *self) {
    const Method *method = &vtbl(self)->texture;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ const Session *session(void) { return (const Session *)PS2_PTR(av1_g_00421f38); }
static __inline__ const Player *session_player(void) { return (const Player *)PS2_PTR(session()->has_player ? session()->player : 0); }

static __inline__ bool is_in_state(s32 state, s32 wanted) { return state == wanted; }

/* Whether the player is dancing, was just dancing or is about to. */
static __inline__ bool is_dancing(const PlayerState *state) { return is_in_state(state->last_state, 31) || is_in_state(state->state, 31) || state->dancing != 0; }

/* Sets up the "Control Information" dialog: which button does what, for what the player is doing now. */
extern "C" void func_0011C6F0(ControlsDialog *self) {
    const Method *method;
    f32 width, height;
    const void *title;
    method = &vtbl(self)->open;
    PS2_CALLFN(void, (void *, const void *), method->fn)((u8 *)self + method->delta, av1_g_003efe70);
    width = av1_fn_0033f728() * 0.7f;
    height = av1_fn_0033f760() * 0.63f;
    method = &vtbl(self)->set_image;
    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)self + method->delta, icons(self), 9, 0, 1, 1);
    title = av1_g_003f0c18;
    method = &vtbl(self)->set_anchor;
    PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)self + method->delta, 0.5f, 0.5f);
    method = &vtbl(self)->set_size;
    PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)self + method->delta, width, height);
    method = &vtbl(self)->set_title;
    PS2_CALLFN(void, (void *, const void *), method->fn)((u8 *)self + method->delta, title);
    method = &vtbl(self)->set_title_font;
    PS2_CALLFN(void, (void *, f32, f32, f32), method->fn)((u8 *)self + method->delta, 48.0f, -4.0f, 0.5f);
    method = &vtbl(self)->set_title_shadow;
    PS2_CALLFN(void, (void *, s32, s32, s32, s32), method->fn)((u8 *)self + method->delta, 1, 0xff, 2, 2);
    method = &vtbl(self)->set_title_colour;
    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)self + method->delta, 0.82f, 0.48f, 0.14f, 1.0f);
    method = &vtbl(self)->set_colour;
    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)self + method->delta, 0.0f, 0.0f, 0.0f, 0.0f);
    method = &vtbl(self)->set_margins;
    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)self + method->delta, 0.0f, 0.0f, 0.0f, 40.0f);
    av1_fn_003404c8(self->picture, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_0033b8e0(&self->actions);
    av1_fn_0033bf80(&self->actions, 28.0f, -4.0f, 0.0f);
    av1_fn_0033bf60(&self->actions, 1, 0xff, 2, 2);
    av1_fn_0033bf98(&self->actions, 0.5f);
    av1_fn_0033bf08(&self->actions, 0.87f, 0.66f, 0.24f, 1.0f);
    av1_fn_0033bf28(&self->actions, 0.87f, 0.66f, 0.24f, 1.0f);
    av1_fn_0033bf48(&self->actions, 1.0f, 1.0f);
    av1_fn_003402f0(&self->actions, 0.0f, 0.0f);
    if (((const Level *)PS2_PTR(session()->level))->number == 13 || ((const Level *)PS2_PTR(session()->level))->number == 17) {
        av1_fn_0033bc00(&self->actions, av1_g_00421140, ACTION_CIRCLE);
        av1_fn_0033bc00(&self->actions, av1_g_00421148, ACTION_SQUARE);
        av1_fn_0033bc00(&self->actions, av1_g_00421150, ACTION_CROSS);
        av1_fn_0033bc00(&self->actions, av1_g_00421158, ACTION_L1);
        av1_fn_0033bc00(&self->actions, av1_g_003f0c30, ACTION_L2);
        av1_fn_0033bc00(&self->actions, av1_g_003f0c48, ACTION_R2);
        av1_fn_0033c520(&self->actions, ACTION_CIRCLE, icons(self), 22);
        av1_fn_0033c520(&self->actions, ACTION_SQUARE, icons(self), 24);
        av1_fn_0033c520(&self->actions, ACTION_CROSS, icons(self), 23);
        av1_fn_0033c520(&self->actions, ACTION_L1, icons(self), 28);
        av1_fn_0033c520(&self->actions, ACTION_L2, icons(self), 29);
        av1_fn_0033c520(&self->actions, ACTION_R2, icons(self), 27);
        av1_fn_0033c580(&self->actions, ACTION_L1, 1.4f, 1.0f);
        av1_fn_0033c5d8(&self->actions, ACTION_L1, -10.0f, 0.0f);
        av1_fn_0033c580(&self->actions, ACTION_L1, 1.4f, 0.8f);
        av1_fn_0033c5d8(&self->actions, ACTION_L1, -10.0f, 0.0f);
        av1_fn_0033c580(&self->actions, ACTION_L2, 1.4f, 1.1f);
        av1_fn_0033c580(&self->actions, ACTION_R2, 1.4f, 1.1f);
        av1_fn_0033c5d8(&self->actions, ACTION_L2, -10.0f, 0.0f);
        av1_fn_0033c5d8(&self->actions, ACTION_R2, -10.0f, 0.0f);
        av1_fn_0033c500(&self->actions, 2);
    } else {
        const PlayerState *state = (const PlayerState *)PS2_PTR(session_player()->state);
        if (is_in_state(state->state, 20)) {
            av1_fn_0033bc00(&self->actions, av1_g_00421160, ACTION_CIRCLE);
            av1_fn_0033bc00(&self->actions, av1_g_00421168, ACTION_SQUARE);
            av1_fn_0033bc00(&self->actions, av1_g_00421178, ACTION_CROSS);
            av1_fn_0033bc00(&self->actions, av1_g_003f0c60, ACTION_L1);
            av1_fn_0033bc00(&self->actions, av1_g_00421188, ACTION_R1);
            av1_fn_0033c520(&self->actions, ACTION_CIRCLE, icons(self), 22);
            av1_fn_0033c520(&self->actions, ACTION_SQUARE, icons(self), 24);
            av1_fn_0033c520(&self->actions, ACTION_CROSS, icons(self), 23);
            av1_fn_0033c520(&self->actions, ACTION_L1, icons(self), 28);
            av1_fn_0033c520(&self->actions, ACTION_R1, icons(self), 26);
            av1_fn_0033c580(&self->actions, ACTION_L1, 1.4f, 0.8f);
            av1_fn_0033c580(&self->actions, ACTION_R1, 1.4f, 0.8f);
            av1_fn_0033c5d8(&self->actions, ACTION_L1, -10.0f, 0.0f);
            av1_fn_0033c5d8(&self->actions, ACTION_R1, -10.0f, 0.0f);
            av1_fn_0033c500(&self->actions, 1);
            av1_fn_003402f0(&self->actions, 0.0f, -60.0f);
        } else if (is_dancing(state)) {
            av1_fn_0033bc00(&self->actions, av1_g_00421190, ACTION_CIRCLE);
            av1_fn_0033bc00(&self->actions, av1_g_004211a0, ACTION_SQUARE);
            av1_fn_0033bc00(&self->actions, av1_g_004211b0, ACTION_TRIANGLE);
            av1_fn_0033bc00(&self->actions, av1_g_004211c0, ACTION_CROSS);
            av1_fn_0033bc00(&self->actions, av1_g_004211d0, ACTION_STICK);
            av1_fn_0033c520(&self->actions, ACTION_CIRCLE, icons(self), 22);
            av1_fn_0033c520(&self->actions, ACTION_SQUARE, icons(self), 24);
            av1_fn_0033c520(&self->actions, ACTION_CROSS, icons(self), 23);
            av1_fn_0033c520(&self->actions, ACTION_TRIANGLE, icons(self), 25);
            av1_fn_0033c520(&self->actions, ACTION_STICK, icons(self), 31);
            av1_fn_0033c500(&self->actions, 1);
            av1_fn_003402f0(&self->actions, 0.0f, -60.0f);
        } else {
            av1_fn_0033bc00(&self->actions, av1_g_00421160, ACTION_CIRCLE);
            av1_fn_0033bc00(&self->actions, av1_g_004211d8, ACTION_SQUARE);
            av1_fn_0033bc00(&self->actions, av1_g_00421150, ACTION_CROSS);
            av1_fn_0033bc00(&self->actions, av1_g_004211e8, ACTION_TRIANGLE);
            av1_fn_0033bc00(&self->actions, av1_g_004211f0, ACTION_L1);
            av1_fn_0033bc00(&self->actions, av1_g_00421200, ACTION_R1);
            av1_fn_0033bc00(&self->actions, av1_g_003f0c78, ACTION_L2);
            av1_fn_0033bc00(&self->actions, av1_g_003f0c78, ACTION_R2);
            av1_fn_0033c520(&self->actions, ACTION_CIRCLE, icons(self), 22);
            av1_fn_0033c520(&self->actions, ACTION_SQUARE, icons(self), 24);
            av1_fn_0033c520(&self->actions, ACTION_CROSS, icons(self), 23);
            av1_fn_0033c520(&self->actions, ACTION_TRIANGLE, icons(self), 25);
            av1_fn_0033c520(&self->actions, ACTION_L1, icons(self), 28);
            av1_fn_0033c520(&self->actions, ACTION_R1, icons(self), 26);
            av1_fn_0033c520(&self->actions, ACTION_L2, icons(self), 29);
            av1_fn_0033c520(&self->actions, ACTION_R2, icons(self), 27);
            av1_fn_0033c580(&self->actions, ACTION_L1, 1.4f, 0.8f);
            av1_fn_0033c580(&self->actions, ACTION_R1, 1.4f, 0.8f);
            av1_fn_0033c5d8(&self->actions, ACTION_L1, -10.0f, 0.0f);
            av1_fn_0033c5d8(&self->actions, ACTION_R1, -10.0f, 0.0f);
            av1_fn_0033c580(&self->actions, ACTION_L2, 1.4f, 1.1f);
            av1_fn_0033c580(&self->actions, ACTION_R2, 1.4f, 1.1f);
            av1_fn_0033c5d8(&self->actions, ACTION_L2, -10.0f, 0.0f);
            av1_fn_0033c5d8(&self->actions, ACTION_R2, -10.0f, 0.0f);
            av1_fn_0033c500(&self->actions, 2);
        }
    }
    av1_fn_0033c510(&self->actions, 10.0f);
    av1_fn_0033c080(&self->actions, 4.0f, 4.0f, 4.0f, 4.0f);
    av1_fn_00340248(&self->actions, width * 0.5f, self->actions.height * 0.6f + self->top);
    av1_fn_00335e88(self->hints, 0, av1_g_00420db8, icons(self), 0x16);
    av1_fn_003403f0(self->back, 20000);
    method = &vtbl(self)->fade;
    PS2_CALLFN(void, (void *, s32, f32), method->fn)((u8 *)self + method->delta, 0, 0.75f);
    method = &vtbl(self)->show;
    PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)self + method->delta, 1);
}
