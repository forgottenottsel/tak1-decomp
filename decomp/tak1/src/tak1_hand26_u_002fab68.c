#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad00[0x28]; s32 place; /* Vec3 */ u8 pad2c[0x30]; } Joint;
typedef struct { u8 pad00[8]; s32 joints; /* Joint[] */ u32 count; } JointList;
typedef struct { s32 methods; s32 list; /* JointList */ u8 is_valid; } JointListRef;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;      /* 0x040 */
    u8 pad050[0x1a0];
    JointListRef joints;    /* 0x1f0 */
    u8 pad1fc[4];
    f32 mass;               /* 0x200 */
    u8 pad204[0x8c];
    ps2_u128 target;        /* 0x290 */
    u8 pad2a0[0xb0];
    ps2_u128 last_position; /* 0x350 */
    u8 pad360[0xb4];
    f32 energy;             /* 0x414 */
} Body;

extern f32 av1_gp_0042b01c; /* gravity, 9.81 */
extern u8 av1_g_0042ce80[]; /* the way up, a quadword */

static __inline__ f32 vec_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }

/* Stores the x, y and z lanes. Returns the vector, as the original's operator= does. */
static __inline__ Vec3 vec3_set(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    to->y = vec_y(v);
    to->z = vec_z(v);
    return *to;
}

/* A Vec3 at any address as a quadword. */
static __inline__ ps2_u128 vec3_load(const Vec3 *from) {
    const u8 *at = (const u8 *)from;
    ps2_u128 high = PS2_LQ_FLOOR(at + 0x10), low = PS2_LQ_FLOOR(at);
    PS2_MMI_MTSAB(PS2_ADDR(at), 0);
    PS2_MMI_QFSRV_NV(low, high, low);
    return low;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, const ps2_u128 *b) {
    ps2_u128 sum;
    PS2_VU0J_V3(add, xyzw, sum, a, *b);
    return sum;
}

/* Dot product, left in lane x. */
static __inline__ ps2_u128 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 product, one;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, product, a, b);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_T(acc, product);
    PS2_VU0J_MADDZK_T(product, one, acc, product);
    return product;
}

/* A number times lane x of a vector. */
static __inline__ f32 times_x(f32 number, ps2_u128 v) {
    ps2_u128 product;
    PS2_VU0J_QMTC2(product, number);
    PS2_VU0J_VBCK(mul, x, x, product, product, v);
    PS2_MMI_W0_F(number, product);
    return number;
}

static __inline__ JointList *joint_list(const JointListRef *ref) {
    s32 list = 0;
    if (ref->is_valid) list = ref->list;
    return (JointList *)PS2_PTR(list);
}

/* Moves a body and all its joints by an offset, and takes the height it gained or lost into account in its energy. */
s32 func_002FAB68(Body *self, ps2_u128 offset) {
    JointList *list;

    self->target = vec_add(self->target, &offset);
    self->position = vec_add(self->position, &offset);
    self->last_position = vec_add(self->last_position, &offset);
    list = joint_list(&self->joints);
    if (list != 0) {
        u32 i = 0;
        while (i < list->count) {
            Vec3 *place = (Vec3 *)PS2_PTR(((Joint *)PS2_PTR(list->joints))[i++].place);
            vec3_set(place, vec_add(vec3_load(place), &offset));
        }
    }
    self->energy += times_x(-self->mass * av1_gp_0042b01c, vec_dot(offset, *(const ps2_u128 *)(const void *)av1_g_0042ce80));
    return 1;
}
