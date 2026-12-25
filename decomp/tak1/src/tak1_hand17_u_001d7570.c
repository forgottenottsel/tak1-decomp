#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Pointer to a member function. */
typedef struct { s32 adjust, code; } Method;
typedef struct { s32 methods; s32 object; Method method; } Handler;
typedef struct {
    s32 pad000;
    s32 methods;           /* 0x004 */
    u8 pad008[0x98];
    Handler handlers[4];   /* 0x0a0 */
} State;

extern void *av1_fn_00203560(void *state, s32 body, s32 controls); /* constructor of the base class */
extern const u8 av1_g_004021d0[]; /* methods of this class */
extern const u8 av1_g_004022d0[]; /* methods of its handlers */
extern const u8 av1_g_004022b8[]; /* methods of its handlers */
extern const u8 av1_g_004263b8[];
extern const u8 av1_g_004263c0[];
extern const u8 av1_g_004263c8[];
extern const u8 av1_g_004263d0[];

#define METHOD(g) (*(const Method *)(const void *)(g))

static __inline__ void handler_init(Handler *handler, State *object, Method method) {
    handler->methods = PS2_ADDR(av1_g_004022b8);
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
s32 func_001D7570(State *self, s32 body, s32 controls) {
    av1_fn_00203560(self, body, controls);
    state_init(self, av1_g_004021d0, av1_g_004022d0, METHOD(av1_g_004263b8));
    handler_init(&self->handlers[1], self, METHOD(av1_g_004263c0));
    handler_init(&self->handlers[2], self, METHOD(av1_g_004263c8));
    handler_init(&self->handlers[3], self, METHOD(av1_g_004263d0));
    return PS2_ADDR(self);
}
