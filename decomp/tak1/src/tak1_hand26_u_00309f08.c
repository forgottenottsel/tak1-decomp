#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Body;
typedef struct { u8 pad00[0xc8]; s32 body; } Script;

extern f32 av1_fn_002be0f8(void *self, void *context);              /* takes a number from the script's stack */
extern void av1_fn_002bdfe0(void *self, void *context, f32 number); /* puts one on it */
extern f32 av1_fn_0037cdc8(f32 x, f32 z);                           /* atan2 */

static __inline__ f32 vec_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }

/* number - v.x and number - v.z, in lane x. */
static __inline__ ps2_u128 minus_x(f32 number, ps2_u128 v) {
    ps2_u128 rest;
    PS2_VU0J_QMTC2(rest, number);
    PS2_VU0J_VBC(sub, x, x, rest, rest, v);
    return rest;
}
static __inline__ ps2_u128 minus_z(f32 number, ps2_u128 v) {
    ps2_u128 rest;
    PS2_VU0J_QMTC2(rest, number);
    PS2_VU0J_VBC(sub, z, x, rest, rest, v);
    return rest;
}

/* Script function: the direction, as an angle, from the body to a place on the ground. */
void func_00309F08(Script *self, void *context) {
    f32 z = av1_fn_002be0f8(self, context);
    f32 x = av1_fn_002be0f8(self, context);
    ps2_u128 position = ((const Body *)PS2_PTR(self->body))->position;

    av1_fn_002bdfe0(self, context, av1_fn_0037cdc8(vec_x(minus_x(x, position)), vec_x(minus_z(z, position))));
}
