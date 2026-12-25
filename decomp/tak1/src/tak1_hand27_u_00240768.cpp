#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A matrix without fourth column, stored by columns. */
typedef struct {
    f32 m[3][3];
} Rotation;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad_00[0x20];
    s32 rotation; /* 0x20, Rotation */
    s32 position; /* 0x24, Vec3 */
} Body;

/* A feature that touches: bit 0 the sign, bits 1-2 the axis, bit 3 which body. */
typedef struct {
    u8 pad_000[0x30];
    s32 bodies[2];     /* 0x030, Body */
    s32 flags;         /* 0x038 */
    u8 pad_03c[0x94];
    s32 count;         /* 0x0d0 */
    u32 features[0xf3]; /* 0x0d4 */
    ps2_u128 normal;   /* 0x4a0 */
} Contact;

enum { FEATURE_POSITIVE = 1, FEATURE_SECOND_BODY = 8, CONTACT_HAS_NORMAL = 0x20 };

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* A number held in the vector unit. */
struct Number {
    ps2_u128 v;
};
static __inline__ Number number(ps2_u128 v) {
    Number n;
    n.v = v;
    return n;
}
static __inline__ Number from_f32(f32 value) {
    ps2_u128 v;
    PS2_VU0J_QMTC2(v, value);
    return number(v);
}

/* One lane of a vector: it can be read as a number and changed. */
class LaneX {
    ps2_u128 &vector;

public:
    LaneX(ps2_u128 &of) : vector(of) {}
    Number plus(Number by) const { ps2_u128 a = vector, b = by.v, r; PS2_VU0J_VBC(add, x, x, r, a, b); return number(r); }
    Number minus(Number by) const { ps2_u128 a = vector, b = by.v, r; PS2_VU0J_VBC(sub, x, x, r, a, b); return number(r); }
    void set(Number by) { ps2_u128 v = vector, lane = by.v; PS2_VU0J_VBCK_VF0(add, x, x, v, lane); vector = v; }
    void operator+=(f32 by) { set(plus(from_f32(by))); }
    void operator-=(f32 by) { set(minus(from_f32(by))); }
};
class LaneY {
    ps2_u128 &vector;

public:
    LaneY(ps2_u128 &of) : vector(of) {}
    Number plus(Number by) const { ps2_u128 a = vector, b = by.v, r; PS2_VU0J_VBC(add, y, x, r, b, a); return number(r); }
    Number minus(Number by) const { ps2_u128 a = vector, b = by.v, r; PS2_VU0J_VBC(sub, x, y, r, a, b); PS2_VU0J_VBC_VF0(add, y, x, r, r); return number(r); }
    void set(Number by) { ps2_u128 v = vector, lane = by.v; PS2_VU0J_VBCK_VF0(add, x, y, v, lane); vector = v; }
    void operator+=(f32 by) { set(plus(from_f32(by))); }
    void operator-=(f32 by) { set(minus(from_f32(by))); }
};
class LaneZ {
    ps2_u128 &vector;

public:
    LaneZ(ps2_u128 &of) : vector(of) {}
    Number plus(Number by) const { ps2_u128 a = vector, b = by.v, r; PS2_VU0J_VBC(add, z, x, r, b, a); return number(r); }
    Number minus(Number by) const { ps2_u128 a = vector, b = by.v, r; PS2_VU0J_VBC(sub, x, z, r, a, b); PS2_VU0J_VBC_VF0(add, z, x, r, r); return number(r); }
    void set(Number by) { ps2_u128 v = vector, lane = by.v; PS2_VU0J_VBCK_VF0(add, x, z, v, lane); vector = v; }
    void operator+=(f32 by) { set(plus(from_f32(by))); }
    void operator-=(f32 by) { set(minus(from_f32(by))); }
};

class Vector {
public:
    ps2_u128 q;
    Vector() {}
    LaneX x() { return LaneX(q); }
    LaneY y() { return LaneY(q); }
    LaneZ z() { return LaneZ(q); }
};

/* A vector turned by a matrix. */
static __inline__ ps2_u128 rotate(const Rotation *r, ps2_u128 v) {
    f32 x = vec_x(v), y = vec_y(v), z = vec_z(v);
    return vec_make(x * r->m[0][0] + y * r->m[1][0] + z * r->m[2][0],
                    x * r->m[0][1] + y * r->m[1][1] + z * r->m[2][1],
                    x * r->m[0][2] + y * r->m[1][2] + z * r->m[2][2]);
}

/* Three floats at an address that need not be aligned. */
static __inline__ ps2_u128 vec3_load(const Vec3 *v) {
    ps2_u128 q;
    PS2_MMI_LOAD_UNALIGNED(q, v);
    return q;
}

static __inline__ void vec3_set(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

static __inline__ const Rotation *body_rotation(const Contact *contact, s32 i) {
    return (const Rotation *)PS2_PTR(((const Body *)PS2_PTR(contact->bodies[i]))->rotation);
}
static __inline__ const Vec3 *body_position(const Contact *contact, s32 i) {
    return (const Vec3 *)PS2_PTR(((const Body *)PS2_PTR(contact->bodies[i]))->position);
}

/* Finds the direction in which two touching bodies push each other apart: from the box sides that touch, or
 * else from centre to centre. */
extern "C" void func_00240768(Contact *contact) {
    if (contact->count > 0) {
        Vector sides[2];
        s32 i;

        sides[0].q = vec_zero();
        sides[1].q = vec_zero();
        for (i = 0; i < contact->count; i++) {
            u32 feature = contact->features[i];
            u32 on_second = feature & FEATURE_SECOND_BODY;
            s32 body = on_second != 0;
            if ((feature & FEATURE_POSITIVE) == 0) {
                switch (feature >> 1 & 3) {
                case 0: sides[body].x() -= 1.0f; break;
                case 1: sides[body].y() -= 1.0f; break;
                case 2: sides[body].z() -= 1.0f; break;
                }
            } else {
                switch (feature >> 1 & 3) {
                case 0: sides[body].x() += 1.0f; break;
                case 1: sides[body].y() += 1.0f; break;
                case 2: sides[body].z() += 1.0f; break;
                }
            }
        }
        ps2_u128 second = rotate(body_rotation(contact, 1), sides[1].q);
        ps2_u128 first = rotate(body_rotation(contact, 0), sides[0].q);
        contact->normal = vec_sub(second, first);
    } else {
        const Vec3 *to = body_position(contact, 0);
        const Vec3 *from = body_position(contact, 1);
        Vec3 apart;
        vec3_set(&apart, to->x - from->x, to->y - from->y, to->z - from->z);
        contact->normal = vec3_load(&apart);
    }
    contact->flags |= CONTACT_HAS_NORMAL;
}
