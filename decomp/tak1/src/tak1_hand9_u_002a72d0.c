#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s32 handle; u8 pad4[0xc]; Vec3 pos; u8 pad1c[0xa8]; } Slot;

extern void *av1_g_00440d1c;

static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ Vec3 set_vec(Vec3 *v, ps2_u128 q) {
    PS2_MMI_SW_W0(&v->x, q);
    v->y = lane_y(q);
    v->z = lane_z(q);
    return *v;
}

/* Moves the slot a handle names. Returns 0 when the handle is stale. */
s32 func_002A72D0(s32 handle, ps2_u128 *pos) {
    Slot *slot = &((Slot *)av1_g_00440d1c)[handle & 0xffff];
    if (slot->handle != handle) return 0;
    set_vec(&slot->pos, *pos);
    return 1;
}
