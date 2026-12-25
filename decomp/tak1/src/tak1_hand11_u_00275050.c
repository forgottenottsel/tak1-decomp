#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 kind;      /* 0x00 */
    u8 flags;     /* 0x01 */
    Vec3 from;    /* 0x04 */
    Vec3 to;      /* 0x10 */
    f32 start;    /* 0x1c */
    f32 length;   /* 0x20 */
} Slot;

typedef struct {
    u8 pad00[0x50];
    Slot slots[5]; /* 0x50 */
} SlotOwner;

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* Stores the first three lanes and returns the stored vector. */
static __inline__ Vec3 vec3_assign(Vec3 *out, ps2_u128 v) {
    PS2_MMI_SW_W0(&out->x, v);
    out->y = vec_y(v);
    out->z = vec_z(v);
    return *out;
}

static __inline__ void vec3_set(Vec3 *out, const ps2_u128 *v) { vec3_assign(out, *v); }

/* Fills one of the five slots; other indices are ignored. */
void func_00275050(SlotOwner *self, u32 index, s32 kind, s32 flags, const ps2_u128 *from, const ps2_u128 *to, f32 start, f32 length) {
    if (index < 5) {
        self->slots[index].kind = (u8)kind;
        self->slots[index].flags = (u8)flags;
        vec3_set(&self->slots[index].from, from);
        vec3_set(&self->slots[index].to, to);
        self->slots[index].start = start;
        self->slots[index].length = length;
    }
}
