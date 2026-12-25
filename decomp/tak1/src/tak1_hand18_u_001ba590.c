#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 yes; } Answer;
typedef struct {
    u8 pad000[0x108];
    s32 lifted;      /* 0x108 */
    u8 pad10c[0x44];
    s32 pulled;      /* 0x150 */
    u8 pad154[0x1c4];
    s32 action;      /* 0x318 */
    s32 pad31c;
    s32 next_action; /* 0x320 */
} Hands;
typedef struct {
    u8 pad00[0x60];
    s16 drop_delta; s16 pad62; s32 drop;          /* 0x60 */
    u8 pad68[0x28];
    s16 stop_delta; s16 pad92; s32 stop;          /* 0x90 */
    u8 pad98[0x10];
    s16 settle_delta; s16 padaa; s32 settle;      /* 0xa8 */
} Methods;
typedef struct { u8 pad000[0x30]; s32 methods; u8 pad034[0xc]; ps2_u128 position; u8 pad050[0x218]; s32 kind; } Item;
typedef struct {
    u8 pad0000[0x32c];
    s32 state;            /* 0x032c */
    u8 pad0330[0x3b18];
    s32 hands;            /* 0x3e48 */
    u8 pad3e4c[0x330];
    s32 checkpoint;       /* 0x417c */
    u8 pad4180[0x60];
    ps2_u128 start;       /* 0x41e0 */
    u8 pad41f0[0x90];
    f32 start_heading;    /* 0x4280 */
    u8 pad4284[0x24];
    u8 restarts;          /* 0x42a8 */
    u8 pad42a9[0x1eb];
    s32 held;             /* 0x4494 */
    u8 pad4498[0x28];
    ps2_u128 hand;        /* 0x44c0 */
    u8 pad44d0[0x14];
    f32 fade;             /* 0x44e4 */
    f32 fade_goal;        /* 0x44e8 */
    f32 fade_time;        /* 0x44ec */
} Player;
typedef struct { s32 pad00; s32 mode; } Level;
typedef struct { u8 pad000[0x21c]; s32 level; } Game;

enum { ACTION_LIFT = 20, ACTION_PULL = 26, ACTION_THROW = 28, KIND_RAFT = 163, KIND_BOAT = 164, STATE_RESTART = 10 };
enum { MESSAGE_CHECKPOINT = 0xc0044, MESSAGE_RACE_LOST = 0x2004a };

#define HANDS(self) ((Hands *)PS2_PTR((self)->hands))
#define METHODS(item) ((const Methods *)PS2_PTR((item)->methods))
#define SEND(item, method) PS2_CALLFN(void, (s32), METHODS(item)->method)(PS2_ADDR(item) + METHODS(item)->method##_delta)

extern s32 av1_gp_00421f38;       /* the game */
extern s32 av1_g_004283ac;        /* the log */
extern const char av1_g_003fbf00[];
extern u8 av1_g_004442a8[];       /* message queue */
extern void av1_fn_001c4750(s32 hands, s32 action, s32 a2, s32 a3);
extern void av1_fn_001c48a8(s32 hands, s32 a1);
extern s32 av1_fn_001c19a0(void *player, s32 animation, s32 is_looped, s32 is_blended, s32 start, s32 layer);
extern void av1_fn_002dc8b8(void *item, f32 speed);
extern void av1_fn_001ba828(void *player, s32 item);
extern void av1_fn_002c3b48(void *queue, s32 message, const void *data, void *sender);
extern s32 av1_fn_00136bf0(void);
extern void av1_fn_0013d530(s32 checkpoints, s32 checkpoint);
extern void av1_fn_0022a780(s32 log, const char *format, ...);
extern void av1_fn_001bad48(void *player, ps2_u128 position, f32 heading);
extern void av1_fn_002c3920(void *queue, s32 message, const void *data, void *sender, s32 to);

static __inline__ s32 is_now(const Hands *hands, s32 action) { return hands->action == action; }
static __inline__ s32 is_next(const Hands *hands, s32 action) { return hands->next_action == action; }
static __inline__ Answer is_lifting(const Hands *hands) {
    Answer a;
    a.yes = is_now(hands, ACTION_LIFT) || is_next(hands, ACTION_LIFT) || hands->lifted;
    return a;
}
static __inline__ Answer is_pulling(const Hands *hands) {
    Answer a;
    a.yes = is_now(hands, ACTION_PULL) || is_next(hands, ACTION_PULL) || hands->pulled;
    return a;
}
static __inline__ void let_go(Player *self, s32 hands, s32 action) {
    av1_fn_001c4750(hands, action, 0, 1);
    av1_fn_001c19a0(self, 0x100, 1, 1, 0, 1);
}
static __inline__ s32 kind_of(const Item *item) { return item->kind; }
static __inline__ void drop(Player *self, Item *item) {
    PS2_CALLFN(void, (s32, s32), METHODS(item)->drop)(PS2_ADDR(item) + METHODS(item)->drop_delta, 0);
    av1_fn_001c48a8(self->hands, 0);
    item->position = self->hand;
    SEND(item, stop);
    SEND(item, settle);
    if (kind_of(item) == KIND_RAFT || kind_of(item) == KIND_BOAT) av1_fn_002dc8b8(item, 0.0f);
}

/* Puts the player back at the last checkpoint: lets go of everything held, reports the checkpoint and fades in. */
void func_001BA590(Player *self) {
    s32 checkpoint = self->checkpoint;
    if (is_lifting(HANDS(self)).yes) {
        let_go(self, self->hands, ACTION_LIFT);
    } else if (is_pulling(HANDS(self)).yes) {
        let_go(self, self->hands, ACTION_PULL);
    } else if (HANDS(self)->action == ACTION_THROW) {
        av1_fn_001c48a8(self->hands, 1);
    } else if (self->held) {
        drop(self, (Item *)PS2_PTR(self->held));
    }
    av1_fn_001ba828(self, 0);
    av1_fn_002c3b48(av1_g_004442a8, MESSAGE_CHECKPOINT, &checkpoint, self);
    av1_fn_0013d530(av1_fn_00136bf0(), self->checkpoint);
    if (self->restarts == 1) {
        av1_fn_0022a780(av1_g_004283ac, av1_g_003fbf00);
        av1_fn_001bad48(self, self->start, self->start_heading);
    }
    switch (((const Level *)PS2_PTR(((const Game *)PS2_PTR(av1_gp_00421f38))->level))->mode) {
    case 10:
    case 39:
        av1_fn_002c3920(av1_g_004442a8, MESSAGE_RACE_LOST, 0, 0, 0);
        break;
    }
    self->state = STATE_RESTART;
    self->fade_time = 0.0f;
    self->fade = 1.0f;
    self->fade_goal = 1.0f;
}
