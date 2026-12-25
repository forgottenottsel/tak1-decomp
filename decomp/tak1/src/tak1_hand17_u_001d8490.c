#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Pointer to a member function. */
typedef struct { s32 adjust, code; } Method;
typedef struct { s32 methods; s32 object; Method method; } Handler;
typedef struct {
    s32 pad000;
    s32 methods;           /* 0x004 */
    u8 pad008[0x98];
    Handler handlers[7];   /* 0x0a0 */
} State;

extern void *av1_fn_001e17e8(void *state); /* constructor of the base class */
extern const u8 av1_g_00401ef0[]; /* methods of this class */
extern const u8 av1_g_00401ff0[]; /* methods of its handlers */
extern const u8 av1_g_00401fd8[]; /* methods of its handlers */
extern const u8 av1_g_00426438[];
extern const u8 av1_g_00426440[];
extern const u8 av1_g_00426448[];
extern const u8 av1_g_00426450[];
extern const u8 av1_g_00426458[];
extern const u8 av1_g_00426460[];
extern const u8 av1_g_00426468[];

#define METHOD(g) (*(const Method *)(const void *)(g))

static __inline__ void handler_init(Handler *handler, const u8 *methods, State *object, Method method) {
    handler->methods = PS2_ADDR(methods);
    handler->object = PS2_ADDR(object);
    handler->method = method;
}
/* What all such classes share: their methods and the first handler. */
static __inline__ void state_init(State *self, const u8 *methods, const u8 *handler_methods, Method method) {
    self->handlers[0].methods = PS2_ADDR(handler_methods);
    self->methods = PS2_ADDR(methods);
    self->handlers[0].object = PS2_ADDR(self);
    self->handlers[0].method = method;
}

/* Constructs a state: base class first, then a handler for each event, bound to a method of the state. */
s32 func_001D8490(State *self) {
    av1_fn_001e17e8(self);
    state_init(self, av1_g_00401ef0, av1_g_00401ff0, METHOD(av1_g_00426438));
    handler_init(&self->handlers[1], av1_g_00401ff0, self, METHOD(av1_g_00426440));
    handler_init(&self->handlers[2], av1_g_00401ff0, self, METHOD(av1_g_00426448));
    handler_init(&self->handlers[3], av1_g_00401ff0, self, METHOD(av1_g_00426450));
    handler_init(&self->handlers[4], av1_g_00401ff0, self, METHOD(av1_g_00426458));
    handler_init(&self->handlers[5], av1_g_00401ff0, self, METHOD(av1_g_00426460));
    handler_init(&self->handlers[6], av1_g_00401fd8, self, METHOD(av1_g_00426468));
    return PS2_ADDR(self);
}
