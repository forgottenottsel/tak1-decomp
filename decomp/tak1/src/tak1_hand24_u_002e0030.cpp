#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A 3x3 rotation, copied number by number. */
class Matrix3 {
public:
    f32 m[9];

    void set(const Matrix3 &from) {
        m[0] = from.m[0]; m[1] = from.m[1]; m[2] = from.m[2];
        m[3] = from.m[3]; m[4] = from.m[4]; m[5] = from.m[5];
        m[6] = from.m[6]; m[7] = from.m[7]; m[8] = from.m[8];
    }
};

/* A rotation in the first three rows, a place in the last one. */
class Matrix4 {
public:
    union {
        f32 m[16];
        ps2_u128 row[4];
    };

    void set(const Matrix4 &from) {
        m[0] = from.m[0]; m[1] = from.m[1]; m[2] = from.m[2]; m[3] = from.m[3];
        m[4] = from.m[4]; m[5] = from.m[5]; m[6] = from.m[6]; m[7] = from.m[7];
        m[8] = from.m[8]; m[9] = from.m[9]; m[10] = from.m[10]; m[11] = from.m[11];
        m[12] = from.m[12]; m[13] = from.m[13]; m[14] = from.m[14]; m[15] = from.m[15];
    }
    void set(const Matrix3 &from) {
        m[0] = from.m[0]; m[1] = from.m[1]; m[2] = from.m[2]; m[3] = 0.0f;
        m[4] = from.m[3]; m[5] = from.m[4]; m[6] = from.m[5]; m[7] = 0.0f;
        m[8] = from.m[6]; m[9] = from.m[7]; m[10] = from.m[8]; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};

typedef struct {
    ps2_u128 v;
} Vector;

typedef struct {
    u8 pad_00[0xd8];
    s32 local;          /* 0xd8: Matrix4 */
    u8 active;          /* 0xdc */
} Node;

typedef struct {
    s32 node;           /* 0x00: Node */
    Matrix3 rest;       /* 0x04 */
    u8 pad_28[8];
    Vector place;       /* 0x30 */
} Joint;

typedef struct {
    s32 next;           /* 0x00: Chain */
    s32 unk_04;
    s32 count;          /* 0x08 */
    s32 joints;         /* 0x0c: Joint */
    s32 base;           /* 0x10: Matrix4 */
} Chain;

extern "C" {
extern void *av1_fn_002c03d0(void *node); /* where the node is in the world: Matrix4 */
extern void av1_fn_002c07c8(void *node, const void *matrix); /* moves a node */
void func_002E0030(void *chain, s32 always);
}

#define JOINTS(chain) ((const Joint *)PS2_PTR((chain)->joints))

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
/* The way from one point to another. */
static __inline__ ps2_u128 way_between(const Vector *from, const Vector *to) {
    ps2_u128 start = from->v;
    return subtract(to->v, start);
}
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_ACC(acc);
    ps2_u128 out;
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(out, b, a, acc);
    return out;
}
static __inline__ f32 minus_y(ps2_u128 v) {
    ps2_u128 r;
    f32 f;
    PS2_VU0J_VBC_VF0(sub, y, x, r, v);
    PS2_VU0J_QMFC2(f, r);
    return f;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(const Vector *of) {
    ps2_u128 one, sum, a = of->v, b = of->v;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, a, a, b);
    PS2_VU0J_ADDAY_H(acc, a);
    PS2_VU0J_MADDZ_H(sum, one, acc, a);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
typedef u32 OPENTAK_MAY_ALIAS NumberBits;
static __inline__ u32 bits_of(const f32 *x) { return *(const NumberBits *)x; }
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ bool division_overflows(f32 num, f32 den) {
    u32 e = (bits_of(&den) >> 23) & 0xff;
    if (e != 0) return !(((bits_of(&num) >> 23) & 0xff) < e + 0x7f);
    return true;
}
/* A vector divided by a length that is given as its bits. */
static __inline__ ps2_u128 divided(ps2_u128 v, s32 length) {
    f32 by;
    PS2_FPU_MTC1(by, length);
    return scaled(v, 1.0f / by);
}
/* Gives v length 1; false when it is too short for that. */
static __inline__ bool normalize(Vector *v) {
    s32 length = vec_length(v);
    if (division_overflows(1.0f, as_float(length))) return false;
    v->v = divided(v->v, length);
    return true;
}
/* Gives v, which is not short, length 1. */
static __inline__ void unit(Vector *v) {
    v->v = divided(v->v, vec_length(v));
}

/* One turn followed by another. */
static inline Matrix3 operator*(const Matrix3 &a, const Matrix3 &b) {
    Matrix3 out;
    out.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6];
    out.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7];
    out.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8];
    out.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6];
    out.m[4] = a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7];
    out.m[5] = a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8];
    out.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6];
    out.m[7] = a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7];
    out.m[8] = a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8];
    return out;
}
static inline Matrix4 operator*(const Matrix4 &a, const Matrix4 &b) {
    ps2_u128 a0 = a.row[0], a1 = a.row[1], a2 = a.row[2], a3 = a.row[3];
    ps2_u128 b0 = b.row[0], b1 = b.row[1], b2 = b.row[2], b3 = b.row[3];
    Matrix4 out;
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out.row[0] = a0;
    out.row[1] = a1;
    out.row[2] = a2;
    out.row[3] = a3;
    return out;
}

/* The way to a joint from the one before it. */
static __inline__ ps2_u128 way_here(const Joint *joint) { return way_between(&joint[-1].place, &joint->place); }

/* Turns a vector the other way round. */
static __inline__ ps2_u128 rotate_back(const Matrix3 *by, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vector(x * by->m[0] + y * by->m[1] + z * by->m[2], x * by->m[3] + y * by->m[4] + z * by->m[5],
                  x * by->m[6] + y * by->m[7] + z * by->m[8]);
}
static __inline__ void set_axes(Matrix3 *to, ps2_u128 x, ps2_u128 y, ps2_u128 z) {
    to->m[0] = lane_x(x); to->m[1] = lane_y(x); to->m[2] = lane_z(x);
    to->m[3] = lane_x(y); to->m[4] = lane_y(y); to->m[5] = lane_z(y);
    to->m[6] = lane_x(z); to->m[7] = lane_y(z); to->m[8] = lane_z(z);
}
static __inline__ void set_place(Matrix4 *to, ps2_u128 place) {
    PS2_MMI_SW_W0(&to->m[12], place);
    to->m[13] = lane_y(place);
    to->m[14] = lane_z(place);
}
static __inline__ bool is_active(const Node *node) { return node != 0 && node->active != 0; }

/* Turns each joint of a chain, and of the chains after it, towards the next one. */
void func_002E0030(void *chain, s32 always) {
    Chain *self = (Chain *)chain;
    if (!always && !is_active((const Node *)PS2_PTR(JOINTS(self)->node))) {
        return;
    }
    {
        Node *node = (Node *)PS2_PTR(JOINTS(self)->node);
        Matrix4 local, world;
        Matrix3 frame, turned, axes;
        Vector origin;
        const Vector *from = &origin;
        s32 i;

        world.set(*(const Matrix4 *)PS2_PTR(node->local) * *(const Matrix4 *)av1_fn_002c03d0(node) *
                  *(const Matrix4 *)PS2_PTR(self->base));
        origin.v = vector(world.m[12], world.m[13], world.m[14]);
        frame.m[0] = world.m[0]; frame.m[1] = world.m[1]; frame.m[2] = world.m[2];
        frame.m[3] = world.m[4]; frame.m[4] = world.m[5]; frame.m[5] = world.m[6];
        frame.m[6] = world.m[8]; frame.m[7] = world.m[9]; frame.m[8] = world.m[10];
        for (i = 1; i < self->count; i++) {
            Vector way;
            Vector up;

            turned.set(JOINTS(self)[i].rest * frame);
            way.v = rotate_back(&turned, way_here(&JOINTS(self)[i]));
            if (!normalize(&way)) {
                way.v = vector(0.0f, 0.0f, 1.0f);
                up.v = vector(0.0f, 1.0f, 0.0f);
            } else if (lane_x(way.v) > 0.99999f) {
                way.v = vector(1.0f, 0.0f, 0.0f);
                up.v = vector(0.0f, 1.0f, 0.0f);
            } else if (lane_x(way.v) < -0.99999f) {
                way.v = vector(-1.0f, 0.0f, 0.0f);
                up.v = vector(0.0f, 1.0f, 0.0f);
            } else {
                up.v = vector(0.0f, lane_z(way.v), minus_y(way.v));
                unit(&up);
            }
            set_axes(&axes, cross(up.v, way.v), up.v, way.v);
            local.set(axes * JOINTS(self)[i].rest);
            set_place(&local, rotate_back(&frame, way_between(from, &JOINTS(self)[i - 1].place)));
            av1_fn_002c07c8(PS2_PTR(JOINTS(self)[i].node), &local);
            frame.set(axes * turned);
            from = &JOINTS(self)[i - 1].place;
        }
        if (self->next != 0) {
            func_002E0030(PS2_PTR(self->next), 0);
        }
    }
}
