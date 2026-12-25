#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_001e17e8(void *);
extern u8 av1_g_00401dd8[]; /* this class's vtable */
extern u8 av1_g_00401ec0[]; /* handler vtable */
extern u8 av1_g_00401ed8[]; /* handler vtable, first event */
extern u8 av1_g_00426348[];
extern u8 av1_g_00426350[];
extern u8 av1_g_00426358[];
extern u8 av1_g_00426360[];
extern u8 av1_g_00426368[];
extern u8 av1_g_00426370[];
extern u8 av1_g_00426378[];
extern u8 av1_g_00426380[];
extern u8 av1_g_00426388[];

/* Pointer to member function, as SN's compiler lays it out. */
typedef struct {
    s32 adjust;
    s32 code;
} Method;

typedef struct {
    s32 vtable;
    s32 object;
    Method method;
} Handler;

typedef struct {
    s32 field_00;
    s32 vtable;
    u8 pad_08[0x98];
    Handler handlers[9];
} Object;

/* Handler constructor. */
static __inline__ void handler_bind(Handler *handler, Object *object, Method method) {
    handler->vtable = PS2_ADDR(av1_g_00401ec0);
    handler->object = PS2_ADDR(object);
    handler->method = method;
}

#define METHOD(g) (*(const Method *)(const void *)(g))

/* The part every such object shares: its vtable and the first handler. */
static __inline__ void object_init(Object *self, const u8 *vtable, const u8 *handler_vtable, Method method) {
    self->vtable = PS2_ADDR(vtable);
    self->handlers[0].vtable = PS2_ADDR(handler_vtable);
    self->handlers[0].object = PS2_ADDR(self);
    self->handlers[0].method = method;
}

/* Constructor: base class first, then one handler per event, each bound to a method of this object. */
s32 func_001D5CB8(Object *self) {
    av1_fn_001e17e8(self);
    object_init(self, av1_g_00401dd8, av1_g_00401ed8, METHOD(av1_g_00426348));
    handler_bind(&self->handlers[1], self, METHOD(av1_g_00426350));
    handler_bind(&self->handlers[2], self, METHOD(av1_g_00426358));
    handler_bind(&self->handlers[3], self, METHOD(av1_g_00426360));
    handler_bind(&self->handlers[4], self, METHOD(av1_g_00426368));
    handler_bind(&self->handlers[5], self, METHOD(av1_g_00426370));
    handler_bind(&self->handlers[6], self, METHOD(av1_g_00426378));
    handler_bind(&self->handlers[7], self, METHOD(av1_g_00426380));
    handler_bind(&self->handlers[8], self, METHOD(av1_g_00426388));
    return PS2_ADDR(self);
}
