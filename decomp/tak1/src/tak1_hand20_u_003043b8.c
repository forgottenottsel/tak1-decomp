#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Body;
typedef struct { u8 pad00[0xc8]; s32 body; } Script;

extern f32 av1_fn_002be0f8(void *self, void *context);
extern void av1_fn_002bdfe0(void *self, void *context, f32 number);
extern f32 av1_fn_0032b8b0(void *body, const void *place);

static __inline__ void set_x(ps2_u128 *to, f32 x) {
    ps2_u128 v = *to;
    PS2_VU0J_SETI_K(x, v, x);
    *to = v;
}
static __inline__ void set_z(ps2_u128 *to, f32 z) {
    ps2_u128 v = *to;
    PS2_VU0J_SETI_K(z, v, z);
    *to = v;
}
static __inline__ void copy_y(ps2_u128 *to, ps2_u128 from) {
    ps2_u128 v = *to;
    PS2_VU0J_VBCK_VF0(add, y, y, v, from);
    *to = v;
}

/* Script function: asks the body about a place on the ground, at the body's own height. */
void func_003043B8(Script *self, void *context) {
    ps2_u128 place;
    Body *body;

#if !defined(__mips__)
    place = PS2_U128_ZERO;
#endif
    set_z(&place, av1_fn_002be0f8(self, context));
    set_x(&place, av1_fn_002be0f8(self, context));
    body = (Body *)PS2_PTR(self->body);
    copy_y(&place, body->position);
    av1_fn_002bdfe0(self, context, av1_fn_0032b8b0(body, &place));
}
