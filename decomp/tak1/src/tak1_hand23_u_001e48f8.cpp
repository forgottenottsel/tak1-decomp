#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xa]; s16 state; } Motion;
typedef struct { u8 pad00[0x24]; s32 held; } Hands;
typedef struct { u8 pad00[0xdc]; u8 active; } Power;
typedef struct {
    u8 pad000[0xf0];
    s32 motion;     /* 0x0f0 */
    u8 pad0f4[0x34];
    s32 animation;  /* 0x128 */
    u8 pad12c[0x3c];
    s32 animations; /* 0x168 */
} Actor;
typedef struct {
    u8 pad0000[0xa4];
    s32 actor;      /* 0x00a4 */
    u8 pad00a8[0x3da0];
    s32 hands;      /* 0x3e48 */
    u8 pad3e4c[0x467];
    u8 power;       /* 0x42b3 */
} Player;
typedef struct {
    s32 player;     /* 0x000 */
    u8 pad004[0x1dc];
    u8 disabled;    /* 0x1e0 */
    u8 busy;        /* 0x1e1: a gesture is being played */
} Gestures;
/* What the task that waits for the end of a gesture needs to know. */
typedef struct { s32 actor; s32 player; s32 kind; s32 casting; s32 busy; } Wait;
typedef struct { s32 data; } Task;

extern "C" {
extern s32 av1_fn_0021f688(void *entry, s32 a1, s32 flags, s32 a3, s32 stack, s32 priority, s32 a6);
extern void av1_fn_002881e0(const void *sound, s32 player, s32 a2);
extern void av1_fn_00288b30(void *self, void *actor, s32 animation, s32 blend, s32 a4, s32 a5);
extern s32 av1_fn_00298c70(s32 animations, s32 id);
extern s32 av1_fn_002be8c8(void *actor, s32 channel);
extern s32 av1_fn_002dcdb8(s32 player, s32 power);
extern u8 av1_g_001e4718[]; /* the task's entry */
extern u8 av1_g_00422918[]; /* "whoosh" */
}

static inline bool is_active(const Power *power) { return power->active; }
static inline bool power_active(const Power *power) { return power != 0 && is_active(power); }

/* Plays a gesture and starts a task that waits for its end. */
static inline void play(Gestures *self, Actor *actor, s32 id, s32 casting) {
    Task *task;
    av1_fn_00288b30(self, actor, av1_fn_00298c70(actor->animations, id), 4, 0, 0);
    task = (Task *)PS2_PTR(av1_fn_0021f688(av1_g_001e4718, 0, 0x1b000001, 1, 0x2000, 0x80, 0));
    if (task != 0) {
        ((Wait *)PS2_PTR(task->data))->actor = PS2_ADDR(actor);
        ((Wait *)PS2_PTR(task->data))->player = self->player;
        ((Wait *)PS2_PTR(task->data))->kind = 3;
        ((Wait *)PS2_PTR(task->data))->casting = casting;
        ((Wait *)PS2_PTR(task->data))->busy = PS2_ADDR(&self->busy);
    } else {
        self->busy = false;
    }
}

/* Starts the gesture that fits what the player does: one for an active power, one for a hand action. */
extern "C" void func_001E48F8(Gestures *self) {
    Player *player;
    Power *power;
    Actor *actor;
    if (self->disabled) return;
    if (self->busy) return;
    player = (Player *)PS2_PTR(self->player);
    power = (Power *)PS2_PTR(av1_fn_002dcdb8(self->player, player->power));
    actor = (Actor *)PS2_PTR(((Player *)PS2_PTR(self->player))->actor);
    if (power_active(power) == true) {
        if (((Motion *)PS2_PTR(actor->motion))->state == 0x701) return;
        if (actor->animation == av1_fn_00298c70(actor->animations, 0x3e80054)) return;
        self->busy = true;
        av1_fn_002881e0(av1_g_00422918, self->player, 0);
        play(self, actor, 0x3e80054, 0);
    } else if (((Hands *)PS2_PTR(((Player *)PS2_PTR(self->player))->hands))->held != 0) {
        s16 state = (s16)av1_fn_002be8c8(actor, 0);
        if (state < 0x101) return;
        if (state < 0x106 || state == 0x300) {
            self->busy = true;
            play(self, actor, 0x3e80053, 1);
        }
    }
}
