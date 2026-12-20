#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002269d0(void *a0, void *a1, void *a2, void *a3);

typedef struct {
    u8 pad[0x58];
    s16 adj;
    u16 pad5a;
    ps2_u128 *(*fn)(void *self);
} Vt_1b2850;

typedef struct {
    u8 pad[0x30];
    Vt_1b2850 *vt;
} Sub_1b2850;

typedef struct {
    u8 pad[0x10];
    u8 f10[0x10];
    Sub_1b2850 *f20;
} Obj_1b2850;

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* q[1] = value from the vtable getter, q[0] = (0, 1, 0); the array fixes the stack slot order. */
void func_001B2850(Obj_1b2850 *o, void *a1) {
    ps2_u128 q[2];
    Sub_1b2850 *s = o->f20;

    q[1] = *s->vt->fn((u8 *)s + s->vt->adj);
    q[0] = pk(0.0f, 1.0f, 0.0f);
    av1_fn_002269d0(o->f10, &q[1], &q[0], a1);
}
