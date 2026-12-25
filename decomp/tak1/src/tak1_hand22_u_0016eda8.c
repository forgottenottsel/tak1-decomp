#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* 0x16eda8: script command that places something. */

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad_00[0x10];
    Vec3 position;      /* 0x10 */
} Place;

extern f32 av1_fn_002be0f8(void *script, void *context); /* next argument, a number */
extern s32 av1_fn_002be098(void *script, void *context); /* next argument, an object */

static __inline__ void set_x(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(x, *v, f); }
static __inline__ void set_y(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(y, *v, f); }
static __inline__ void set_z(ps2_u128 *v, f32 f) { PS2_VU0J_SETI_K(z, *v, f); }

/* Unpacks a vector; gives back the result, like an assignment. */
static __inline__ Vec3 assign(Vec3 *to, ps2_u128 v) {
    f32 y, z;
    PS2_MMI_SW_W0(&to->x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    to->y = y;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    to->z = z;
    return *to;
}

void func_0016EDA8(void *script, void *context) {
    ps2_u128 position;
#if !defined(__mips__)
    position = PS2_U128_ZERO; /* the game leaves the fourth word unset */
#endif
    set_x(&position, av1_fn_002be0f8(script, context));
    set_y(&position, av1_fn_002be0f8(script, context));
    set_z(&position, av1_fn_002be0f8(script, context));
    assign(&((Place *)PS2_PTR(av1_fn_002be098(script, context)))->position, position);
}
