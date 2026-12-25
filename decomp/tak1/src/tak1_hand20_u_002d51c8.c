#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002d27d8(void *path); /* whether it ends where it starts */

typedef struct {
    s32 from;           /* 0x00: address of a point */
    s32 to;             /* 0x04 */
    u8 pad_08[8];
    ps2_u128 way;       /* 0x10: length 1 */
    union { f32 n; s32 bits; } length; /* 0x20 */
    f32 start;          /* 0x24: distance along the path */
    u8 pad_28[8];
} Segment;

typedef struct {
    u8 pad_00[8];
    f32 length;         /* 0x08 */
    u8 pad_0c[0xc];
    s32 point_count;    /* 0x18 */
    s32 points;         /* 0x1c: address of ps2_u128 */
    s32 segment_count;  /* 0x20 */
    s32 segments;       /* 0x24: address of Segment */
} Path;

#define SEGMENTS(path) ((Segment *)PS2_PTR((path)->segments))
#define POINT(path, i) PS2_ADDR(&((ps2_u128 *)PS2_PTR((path)->points))[i])

static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* v.v, in lane x. */
static __inline__ ps2_u128 dot_self(ps2_u128 v) {
    ps2_u128 one, sq;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, sq, v, v);
    PS2_VU0J_ADDAY_H(acc, sq);
    PS2_VU0J_MADDZ_H(sq, one, acc, sq);
    return sq;
}

/* The length of a vector, as the bits of the number. */
static __inline__ s32 length_bits(ps2_u128 v) {
    f32 length;
    s32 bits;
    PS2_VU0J_QMFC2(length, dot_self(v));
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ ps2_u128 times(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}

/* Sets up the segments between the points of a path: their ends, directions, lengths and where along the path they start. */
void func_002D51C8(Path *self) {
    s32 i;
    f32 start;

    if (av1_fn_002d27d8(self)) {
        for (i = 0; i < self->segment_count - 1; i++) {
            SEGMENTS(self)[i].from = POINT(self, i);
            SEGMENTS(self)[i].to = POINT(self, i + 1);
        }
        SEGMENTS(self)[self->segment_count - 1].from = POINT(self, self->point_count - 1);
        SEGMENTS(self)[self->segment_count - 1].to = POINT(self, 0);
    } else {
        for (i = 0; i < self->segment_count; i++) {
            SEGMENTS(self)[i].from = POINT(self, i);
            SEGMENTS(self)[i].to = POINT(self, i + 1);
        }
    }

    self->length = 0.0f;
    for (i = 0; i < self->segment_count; i++) {
        ps2_u128 from = *(const ps2_u128 *)PS2_PTR(SEGMENTS(self)[i].from);
        ps2_u128 to = *(const ps2_u128 *)PS2_PTR(SEGMENTS(self)[i].to);
        ps2_u128 way = minus(to, from);

        SEGMENTS(self)[i].length.bits = length_bits(way);
        self->length += SEGMENTS(self)[i].length.n;
        if (SEGMENTS(self)[i].length.n != 0.0f) way = times(way, 1.0f / SEGMENTS(self)[i].length.n);
        SEGMENTS(self)[i].way = way;
    }

    start = 0.0f;
    for (i = 0; i < self->segment_count; i++) {
        SEGMENTS(self)[i].start = start;
        start += SEGMENTS(self)[i].length.n;
    }
}
