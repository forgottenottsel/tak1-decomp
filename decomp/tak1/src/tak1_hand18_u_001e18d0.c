#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta, index; s32 function; } Method; /* pointer to a member function */
typedef struct { s32 methods; s32 object; Method method; } Handler;
typedef struct {
    s32 pad00;
    s32 methods;          /* 0x004 */
    u8 pad008[0xb0];
    Handler handlers[14]; /* 0x0b8 */
    u8 pad198[8];
    s32 target;           /* 0x1a0 */
    s32 pad1a4;
    s32 timer;            /* 0x1a8 */
    s32 count;            /* 0x1ac */
    s32 pad1b0;
    s32 is_done;          /* 0x1b4 */
} State;

#define METHOD(g) (*(const Method *)(const void *)(g))

extern u8 av1_g_00403690[]; /* methods of this state */
extern u8 av1_g_00403780[]; /* methods of its handlers */
extern u8 av1_g_00426608[8];  /* the member functions the handlers call */
extern u8 av1_g_00426610[8];
extern u8 av1_g_00426618[8];
extern u8 av1_g_00426620[8];
extern u8 av1_g_00426628[8];
extern u8 av1_g_00426630[8];
extern u8 av1_g_00426638[8];
extern u8 av1_g_00426640[8];
extern u8 av1_g_00426648[8];
extern u8 av1_g_00426650[8];
extern u8 av1_g_00426658[8];
extern u8 av1_g_00426660[8];
extern u8 av1_g_00426668[8];
extern u8 av1_g_00426670[8];
extern void *av1_fn_001f2098(void *self);

static __inline__ void handler_init(Handler *handler, const State *object, Method method) {
    handler->methods = PS2_ADDR(av1_g_00403780);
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

/* Sets up the state and connects its fourteen handlers to its member functions. */
s32 func_001E18D0(State *self) {
    av1_fn_001f2098(self);
    state_init(self, av1_g_00403690, av1_g_00403780, METHOD(av1_g_00426608));
    handler_init(&self->handlers[1], self, METHOD(av1_g_00426610));
    handler_init(&self->handlers[2], self, METHOD(av1_g_00426618));
    handler_init(&self->handlers[3], self, METHOD(av1_g_00426620));
    handler_init(&self->handlers[4], self, METHOD(av1_g_00426628));
    handler_init(&self->handlers[5], self, METHOD(av1_g_00426630));
    handler_init(&self->handlers[6], self, METHOD(av1_g_00426638));
    handler_init(&self->handlers[7], self, METHOD(av1_g_00426640));
    handler_init(&self->handlers[8], self, METHOD(av1_g_00426648));
    handler_init(&self->handlers[9], self, METHOD(av1_g_00426650));
    handler_init(&self->handlers[10], self, METHOD(av1_g_00426658));
    handler_init(&self->handlers[11], self, METHOD(av1_g_00426660));
    handler_init(&self->handlers[12], self, METHOD(av1_g_00426668));
    handler_init(&self->handlers[13], self, METHOD(av1_g_00426670));
    self->is_done = 0;
    self->target = 0;
    self->timer = 0;
    self->count = 0;
    return PS2_ADDR(self);
}
