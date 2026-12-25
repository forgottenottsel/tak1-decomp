#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Pointer to a member function. */
typedef struct { s32 adjust, code; } Method;
typedef struct { s32 methods; s32 object; Method method; } Handler;
typedef struct {
    s32 pad000;
    s32 methods;           /* 0x004 */
    u8 pad008[0x98];
    Handler handlers[3];   /* 0x0a0 */
    u8 pad0d0[0x40];
    f32 speed;             /* 0x110 */
    f32 lift;
    f32 half_turn;
    f32 quarter_turn;
    f32 blend;             /* 0x120 */
    f32 turn;
    f32 fall_speed;
} State;

extern void *av1_fn_002079c8(void *state); /* constructor of the base class */
extern const u8 av1_g_004026d0[]; /* methods of this class */
extern const u8 av1_g_004027d0[]; /* methods of its handlers */
extern const u8 av1_g_004027b8[]; /* methods of its handlers */
extern const u8 av1_g_004263a0[];
extern const u8 av1_g_004263a8[];
extern const u8 av1_g_004263b0[];
extern const f32 av1_g_0042b84c; /* pi */

#define METHOD(g) (*(const Method *)(const void *)(g))

static __inline__ void handler_init(Handler *handler, State *object, Method method) {
    handler->methods = PS2_ADDR(av1_g_004027b8);
    handler->object = PS2_ADDR(object);
    handler->method = method;
}
/* What all such classes share: their methods and the first handler. */
static __inline__ void state_init(State *self, const u8 *methods, const u8 *handler_methods, Method method) {
    self->methods = PS2_ADDR(methods);
    self->handlers[0].methods = PS2_ADDR(handler_methods);
    self->handlers[0].object = PS2_ADDR(self);
    self->handlers[0].method = method;
}

/* Constructs a state: base class first, then a handler for each event, bound to a method of the state. */
s32 func_001D6988(State *self) {
    av1_fn_002079c8(self);
    state_init(self, av1_g_004026d0, av1_g_004027d0, METHOD(av1_g_004263a0));
    handler_init(&self->handlers[1], self, METHOD(av1_g_004263a8));
    handler_init(&self->handlers[2], self, METHOD(av1_g_004263b0));
    self->speed = 5.0f;
    self->lift = -6.0f;
    self->half_turn = av1_g_0042b84c;
    self->quarter_turn = av1_g_0042b84c * 0.5f;
    self->blend = 0.25f;
    self->turn = av1_g_0042b84c;
    self->fall_speed = 5.0f;
    return PS2_ADDR(self);
}
