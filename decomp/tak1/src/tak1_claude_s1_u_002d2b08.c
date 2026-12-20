#include "ps2_types.h"
extern u8 av1_g_00412770[];
extern void av1_fn_002d3278(void *self, u32 flags);
extern void av1_fn_0021d2b8(void *a0);

struct VtEnt_2d2b08 {
    u8 pad0[8];
    s16 delta;
    s16 pad1;
    void (*fn)(void *, s32);
};

struct Obj_2d2b08 {
    struct Obj_2d2b08 *owner;
    s32 pad04;
    void *items[32];
    s32 pad88[4];
    u8 *tbl;
};

struct Own_2d2b08 {
    u8 pad[0x14];
    struct VtEnt_2d2b08 *vt;
};

void func_002D2B08(struct Obj_2d2b08 *self, s32 flags) {
    void **p;
    s32 i;
    struct Own_2d2b08 *o;

    p = self->items;
    i = 0x1f;
    self->tbl = av1_g_00412770;
    do {
        if (*p != 0) {
            av1_fn_002d3278(*p, 3);
        }
        i--;
        p++;
    } while (i >= 0);
    o = (struct Own_2d2b08 *)self->owner;
    if (o != 0) {
        o->vt->fn((u8 *)o + o->vt->delta, 3);
    }
    if (flags & 1) {
        av1_fn_0021d2b8(self);
    }
}
