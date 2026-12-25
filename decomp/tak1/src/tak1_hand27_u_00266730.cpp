#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Matrix;

extern "C" {
extern f32 av1_fn_002d27d0(const void *path); /* length of the path */
extern s32 av1_fn_00261df0(void *self, s32 column, s32 row, const void *change);
extern void av1_fn_00261fb8(void *self);
extern void av1_fn_00262328(void *self, const void *matrix); /* sets the transform */
extern s32 av1_fn_00332ea8(const void *matrix, void *inverse);
extern void av1_fn_0025d340(void *buffer); /* lock */
extern void av1_fn_0025d350(void *buffer); /* unlock */
}

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} VEntry;

typedef struct {
    u8 unused_00[0x14];
    s32 vtable;
} Path;

typedef union {
    ps2_u128 q;
    struct {
        f32 x, y, z, w;
    } f;
} Row;

struct Matrix {
    Row row[4];
};

typedef struct {
    s32 type;
    u8 unused_04[0xc];
    ps2_u128 position;
    u8 unused_20[0x10];
} Change;

typedef struct {
    u8 unused_00[0x98];
    s32 columns;
    s32 rows;
    u8 unused_a0[0x10];
    u8 buffer[4];
} Cloth;

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }

/* The path's position (slot 0x10) and direction (slot 0x18), at a fraction of its length. */
static __inline__ ps2_u128 position_at(const Path *path, f32 fraction) {
    const VEntry *method = (const VEntry *)PS2_PTR(path->vtable + 0x10);
    return PS2_CALLFN(ps2_u128, (s32, f32), method->fn)(PS2_ADDR(path) + method->delta,
                                                        fraction * av1_fn_002d27d0(path));
}
static __inline__ ps2_u128 direction_at(const Path *path, f32 fraction) {
    const VEntry *method = (const VEntry *)PS2_PTR(path->vtable + 0x18);
    return PS2_CALLFN(ps2_u128, (s32, f32), method->fn)(PS2_ADDR(path) + method->delta,
                                                        fraction * av1_fn_002d27d0(path));
}

static __inline__ ps2_u128 ones(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}
static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 factor) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 cross(const ps2_u128 &a, const ps2_u128 &b) {
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, acc);
    return r;
}
/* A point moved by a matrix. */
static __inline__ ps2_u128 transformed(ps2_u128 v, const Matrix &m) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT_H(r, v, m.row[0].q, m.row[1].q, m.row[2].q, m.row[3].q);
    return r;
}
/* The length of a vector, as the bits of a float. */
static __inline__ s32 length_bits(ps2_u128 v) {
    ps2_u128 one, d;
    PS2_VU0J_ACC(acc);
    f32 length;
    s32 bits;
    one = ones();
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(one, one, acc, d);
    PS2_VU0J_QMFC2(length, one);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ ps2_u128 normalized(ps2_u128 v) {
    f32 length;
    PS2_FPU_MTC1(length, length_bits(v));
    return scaled(v, 1.0f / length);
}

static __inline__ void set_identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_SQC2_VF0(48, m);
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(z, 32, m);
    PS2_VU0J_SQC2(y, 16, m);
    PS2_VU0J_SQC2(x, 0, m);
}

static __inline__ void set_axis(Row *row, const ps2_u128 &v) {
    PS2_MMI_SW_W0(&row->f.x, v);
    row->f.y = lane_y(v);
    row->f.z = lane_z(v);
}

/* Stretches a cloth between two paths: puts its frame halfway, then every point on the line between them. */
extern "C" s32 func_00266730(Cloth *self, const Path *first, const Path *second) {
    Matrix frame, inverse;
    Change change;
    ps2_u128 middle = scaled(add(position_at(first, 0.5f), position_at(second, 0.5f)), 0.5f);
    ps2_u128 along = normalized(add(direction_at(first, 0.5f), direction_at(second, 0.5f)));
    ps2_u128 from = position_at(first, 0.5f);
    ps2_u128 across = subtract(from, position_at(second, 0.5f));

    set_identity(&frame);
    across = normalized(across);
    {
        ps2_u128 normal = normalized(cross(along, across));
        set_axis(&frame.row[0], cross(along, normal));
        set_axis(&frame.row[1], along);
        set_axis(&frame.row[2], normal);
        set_axis(&frame.row[3], middle);
    }
    av1_fn_00262328(self, &frame);
    av1_fn_00332ea8(&frame, &inverse);
    change.type = 2;
    av1_fn_0025d340(self->buffer);
    {
        f32 column_step = 1.0f / (f32)self->columns;
        f32 row_step = 1.0f / (f32)self->rows;
        f32 t = 0.0f;
        for (s32 row = 0; row < self->rows; row++) {
            ps2_u128 start = position_at(first, t);
            ps2_u128 span = subtract(position_at(second, t), start);
            f32 s = 0.0f;
            for (s32 column = 0; column < self->columns; column++) {
                ps2_u128 point = add(start, scaled(span, s));
                change.position = transformed(point, inverse);
                av1_fn_00261df0(self, column, row, &change);
                s += column_step;
            }
            t += row_step;
        }
    }
    av1_fn_00261fb8(self);
    av1_fn_0025d350(self->buffer);
    return 1;
}
