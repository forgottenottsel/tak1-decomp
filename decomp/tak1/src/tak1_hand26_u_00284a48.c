#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 row[3][3]; } Rotation;

typedef struct {
    u8 pad00[8];
    s32 axes;  /* 0x08: Rotation */
    u8 pad0c[0x24];
    s32 side;  /* 0x30 */
} Contact;

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 negated(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }

static __inline__ void set_axis(ps2_u128 *to, const Rotation *m, s32 i) {
    *to = vector(m->row[i][0], m->row[i][1], m->row[i][2]);
}
static __inline__ void negate(ps2_u128 *v) { *v = negated(*v); }

#define AXES(contact) ((const Rotation *)PS2_PTR((contact)->axes))

/* The way out of a box at the side that was hit. */
ps2_u128 func_00284A48(const void *self, const Contact *contact) {
    ps2_u128 normal;

    (void)self;
#if !defined(__mips__)
    PS2_MMI_ZERO_NV(normal); /* the game leaves it unset for a side above 6 */
#endif
    switch (contact->side) {
    case 0:
        PS2_MMI_ZERO_NV(normal);
        break;
    case 1:
        set_axis(&normal, AXES(contact), 0);
        break;
    case 2:
        set_axis(&normal, AXES(contact), 1);
        break;
    case 3:
        set_axis(&normal, AXES(contact), 2);
        break;
    case 5:
        set_axis(&normal, AXES(contact), 1);
        negate(&normal);
        break;
    case 4:
    case 6:
        set_axis(&normal, AXES(contact), 0);
        negate(&normal);
        break;
    }
    return normal;
}
