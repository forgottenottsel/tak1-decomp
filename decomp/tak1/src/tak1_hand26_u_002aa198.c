#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    s32 handle;      /* 0x00: the slot index is in the low 16 bits */
    u8 pad04[0xc];
    s32 target;      /* 0x10: address of target_place once one is set */
    Vec3 target_place; /* 0x14 */
    u8 pad20[0x110];
} Item;

extern s32 av1_g_00440dcc[]; /* item table */

static __inline__ f32 vec_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }

/* Stores the x, y and z lanes. Returns the vector, as the original's operator= does. */
static __inline__ Vec3 vec3_set(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    to->y = vec_y(v);
    to->z = vec_z(v);
    return *to;
}

/* Points an item at a place. Returns 0 if the handle is stale. */
s32 func_002AA198(s32 handle, const ps2_u128 *place) {
    Item *item = (Item *)PS2_PTR(av1_g_00440dcc[0]) + (handle & 0xffff);

    if (item->handle != handle) return 0;
    vec3_set(&item->target_place, *place);
    item->target = PS2_ADDR(&item->target_place);
    return 1;
}
