#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x48]; s16 velocity_delta; s16 pad4a; s32 velocity; } Methods;
typedef struct { s32 methods; } Surface;
typedef struct { s32 kind; u8 pad04[0xb4]; s32 surface; } Contact;
typedef struct { u8 pad00[0x80]; ps2_u128 velocity; } Body;
typedef struct { s32 body; } State;

#define BODY(self) ((Body *)PS2_PTR((self)->body))

extern s32 av1_g_0042c8a0; /* the kind of a solid contact */
extern s32 av1_g_0042c8a4; /* and the bits to compare */
extern s32 av1_fn_00366510(s32 hit, void *point, void *normal);

static __inline__ f32 vec_dot(const ps2_u128 *a, ps2_u128 b) {
    ps2_u128 one, products = *a;
    f32 dot;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, products, b);
    PS2_VU0J_ADDAY_T(acc, products);
    PS2_VU0J_MADDZK_T(one, one, acc, products);
    PS2_VU0J_QMFC2(dot, one);
    return dot;
}
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 factor) { ps2_u128 k; PS2_VU0J_QMTC2(k, factor); PS2_VU0J_VBC(mul, x, xyzw, v, v, k); return v; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 surface_velocity(s32 address, ps2_u128 point) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Surface *)PS2_PTR(address))->methods);
    return PS2_CALLFN(ps2_u128, (s32, ps2_u128), methods->velocity)(address + methods->velocity_delta, point);
}

static __inline__ void stop_into(ps2_u128 *velocity, const ps2_u128 *normal, ps2_u128 surface) {
    f32 into = vec_dot(normal, vec_sub(*velocity, surface));
    if (into < 0.0f) *velocity = vec_sub(*velocity, vec_scaled(*normal, into));
}

/* Takes away the part of a body's velocity that goes into the solid surface it touches. */
void func_001D8150(State *self, const Contact *contact, s32 hit) {
    ps2_u128 point, normal;
    if ((contact->kind & av1_g_0042c8a4) == av1_g_0042c8a0 && av1_fn_00366510(hit, &point, &normal)) {
        stop_into(&BODY(self)->velocity, &normal, surface_velocity(contact->surface, point));
    }
}
