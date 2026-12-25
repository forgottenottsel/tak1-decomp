#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad02; s32 run; } Method;
typedef struct { u8 pad00[0x30]; Method enter, leave; } StateMethods; /* 0x30, 0x38 */
typedef struct { s32 pad00; s32 methods; u8 pad08[0x110]; } State;
typedef struct { u8 pad000[0x320]; s32 action; } Hands;
typedef struct { u8 pad0000[0x3e48]; s32 hands; } Player;
typedef struct {
    s32 player;    /* 0x00 */
    s32 pad04;
    s32 current;   /* 0x08 */
    s32 next;      /* 0x0c */
    State lifting; /* 0x10 */
    State walking; /* 0x128 */
} Machine;

enum { ACTION_LIFT = 20 };

static __inline__ const StateMethods *methods_of(s32 state) { return (const StateMethods *)PS2_PTR(((const State *)PS2_PTR(state))->methods); }
static __inline__ void leave(s32 state) {
    const Method *m = &methods_of(state)->leave;
    PS2_CALLFN(void, (s32), m->run)(state + m->delta);
}
static __inline__ void enter(s32 state) {
    const Method *m = &methods_of(state)->enter;
    PS2_CALLFN(void, (s32), m->run)(state + m->delta);
}
static __inline__ s32 is_lifting(const Player *player) { return ((const Hands *)PS2_PTR(player->hands))->action == ACTION_LIFT; }

/* Picks the state that fits what the player does, changes to it if needed, and returns it. */
s32 func_00207008(Machine *self) {
    if (is_lifting((const Player *)PS2_PTR(self->player))) self->next = PS2_ADDR(&self->lifting);
    else self->next = PS2_ADDR(&self->walking);
    if (self->next != self->current) {
        leave(self->current);
        enter(self->next);
        self->current = self->next;
    }
    return self->current;
}
