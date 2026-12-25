#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002858d0(ps2_u128, ps2_u128, const void *, s32);
extern void av1_fn_002e0030(void *, s32);
extern void av1_fn_002f7788(void *);

typedef struct {
    u8 pad_00[0x60];
    ps2_u128 force;     /* 0x60 */
    u8 pad_70[0x20];
} Body;

typedef struct {
    u8 pad_00[8];
    s32 count;          /* 0x08 */
    u8 pad_0c[0x44];
    s32 contacts;       /* 0x50 */
    s32 bodies;         /* 0x54: Body[count] */
    u8 pad_58[0x45];
    u8 show_box;        /* 0x9d */
    u8 show_all;        /* 0x9e */
    u8 pad_9f[0x81];
    ps2_u128 half_size; /* 0x120 */
    u8 pad_130[0x10];
    u8 world[0x40];     /* 0x140: matrix */
} Rig;

#define BODIES(self) ((Body *)PS2_PTR((self)->bodies))

static __inline__ ps2_u128 vec_zero(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

static __inline__ ps2_u128 vec_negate(ps2_u128 v) {
    PS2_VU0J_V3_VF0(sub, xyzw, v, v);
    return v;
}

static __inline__ u8 shows_all(const Rig *self) { return self->show_all; }
static __inline__ u8 shows_box(const Rig *self) { return self->show_box; }

/* Ends a step of a rig: clears the forces and draws its box if asked. */
void func_002E9BB8(Rig *self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        BODIES(self)[i].force = vec_zero();
    }
    if (self->contacts != 0) {
        av1_fn_002f7788(PS2_PTR(self->contacts));
    }
    av1_fn_002e0030(self, 0);
    if (shows_all(self) || shows_box(self)) {
        av1_fn_002858d0(self->half_size, vec_negate(self->half_size), self->world, 6);
    }
}
