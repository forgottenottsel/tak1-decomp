#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_002be098(void *vm, void *context);
extern void av1_fn_00177ea8(void *vm, void *context, const void *from, s32 a3, s32 t0, void *out, s32 t2);

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* Script call: finds a point for the vector in the first three arguments and returns it in the next three. */
void func_00178208(void *vm, void *context) {
    ps2_u128 from, found;
    f32 *args = (f32 *)av1_fn_002be098(vm, context);
    from = vec3(args[0], args[1], args[2]);
    av1_fn_00177ea8(vm, context, &from, 0, 0, &found, 0);
    PS2_MMI_SW_W0(&args[3], found);
    args[4] = vec_y(found);
    args[5] = vec_z(found);
}
