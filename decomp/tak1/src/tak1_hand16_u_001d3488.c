#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct OPENTAK_MAY_ALIAS { s32 low, high; } Pair;
typedef struct { u8 pad0[8]; s32 owner; Pair range; } Listener;
typedef struct {
    s32 body;          /* 0x000 */
    u8 pad004[4];
    s32 current;       /* 0x008 */
    u8 pad00c[0x10];
    s32 state_a;       /* 0x01c */
    s32 state_b;       /* 0x020 */
    s32 state_c;       /* 0x024 */
    u8 pad028[8];
    s32 state_d;       /* 0x030 */
    s32 state_e;       /* 0x034 */
    u8 pad038[0x60];
    s32 state_f;       /* 0x098 */
    u8 pad09c[0x1c];
    s32 states[7][4];  /* 0x0b8 */
    Listener listener; /* 0x128 */
    u8 pad13c[0x30];
    s32 flags;         /* 0x16c */
    s32 count;         /* 0x170 */
    s32 timer;         /* 0x174 */
} Controller;
typedef struct { u8 pad0000[0x424]; s32 listener; u8 pad0428[0x3d5c]; s32 slots[15]; } Body;

extern u8 av1_g_004262d8[];

static __inline__ void listen(Listener *listener, Controller *owner) {
    Pair range = *(const Pair *)(const void *)av1_g_004262d8;
    listener->owner = PS2_ADDR(owner);
    listener->range = range;
}

/* Sets up a controller's states and clears its body's slots. */
void func_001D3488(Controller *self) {
    s32 i;
    self->current = PS2_ADDR(self->states[1]);
    self->state_d = PS2_ADDR(self->states[5]);
    self->state_e = PS2_ADDR(self->states[6]);
    self->state_b = PS2_ADDR(self->states[4]);
    self->state_a = self->state_c = PS2_ADDR(self->states[3]);
    self->state_f = PS2_ADDR(self->states[0]);
    listen(&self->listener, self);
    ((Body *)PS2_PTR(self->body))->listener = PS2_ADDR(&self->listener);
    self->timer = 0;
    self->flags &= ~2;
    for (i = 0; i < 15; i++) ((Body *)PS2_PTR(self->body))->slots[i] = 0;
    self->count = 0;
}
