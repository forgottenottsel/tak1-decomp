#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_002be098(void *script, s32 stack);
extern f32 av1_fn_002be0f8(void *script, s32 stack);
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */
extern void av1_fn_001b9618(void *actor, ps2_u128 place, f32 speed);
extern const f32 av1_g_0042b840; /* pi */
extern const f32 av1_g_0042b844; /* 2 pi */

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x334];
    f32 heading;       /* 0x384 */
} Actor;

/* Three floats at any address, as a vector. */
static __inline__ ps2_u128 load_vector(const Vec3 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}
typedef s32 OPENTAK_MAY_ALIAS NumberBits;
/* The x and z of `to` minus those of `from`. */
static __inline__ void difference_xz(const Vec3 *to, const ps2_u128 *from, f32 *x, f32 *z) {
    ps2_u128 dx, dz;
    s32 bits;

    bits = *(const NumberBits *)&to->x;
    PS2_VU0J_QMTC2(dx, bits);
    PS2_VU0J_VBC(sub, x, x, dx, dx, *from);
    bits = *(const NumberBits *)&to->z;
    PS2_VU0J_QMTC2(dz, bits);
    PS2_VU0J_VBC(sub, z, x, dz, dz, *from);
    PS2_VU0J_QMFC2(bits, dx);
    PS2_FPU_MTC1(*x, bits);
    PS2_VU0J_QMFC2(bits, dz);
    PS2_FPU_MTC1(*z, bits);
}
/* An angle brought into -pi..pi. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}
static __inline__ f32 heading_to(const Actor *actor, const Vec3 *place) {
    f32 x, z;
    difference_xz(place, &actor->position, &x, &z);
    return wrap_angle(av1_fn_0037cdc8(x, z));
}

/* Script function: turns an actor to a place and sends it there at a speed. */
void func_0016D670(void *script, s32 stack) {
    Actor *actor = (Actor *)av1_fn_002be098(script, stack);
    f32 speed = av1_fn_002be0f8(script, stack);
    const Vec3 *place = (const Vec3 *)av1_fn_002be098(script, stack);

    actor->heading = heading_to(actor, place);
    av1_fn_001b9618(actor, load_vector(place), speed);
}
