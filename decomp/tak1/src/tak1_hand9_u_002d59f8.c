#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x20];
    f32 length; /* 0x20 */
    f32 start;  /* 0x24 */
    u8 pad_28[8];
} Segment_2d59f8;

typedef struct {
    u8 pad_00[8];
    f32 total;     /* 0x08 */
    u8 pad_0c[0x10];
    s32 points;    /* 0x1c: ps2_u128[count + 1] */
    s32 count;     /* 0x20 */
    s32 segments;  /* 0x24: Segment[count] */
    u8 pad_28[0x3c];
    s32 controls;  /* 0x64: ps2_u128[2 * count], two per curve */
} Path_2d59f8;

#define SEGMENT_2d59f8(path, i) (((Segment_2d59f8 *)PS2_PTR((path)->segments))[i])

static __inline__ ps2_u128 scaled_2d59f8(ps2_u128 v, f32 k) {
    ps2_u128 s, r;
    PS2_VU0J_QMTC2(s, k);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, s);
    return r;
}

static __inline__ f32 distance_squared_2d59f8(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, d;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_MMI_W0_F(r, d);
    return r;
}

static __inline__ void add_2d59f8(ps2_u128 *sum, ps2_u128 v) { PS2_VU0J_V3(add, xyzw, *sum, *sum, v); }

static __inline__ ps2_u128 copy_2d59f8(ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_V2(move, xyzw, r, v);
    return r;
}

/* Measures every curve of the path in ten steps (sums of squared step lengths) and where each one starts. */
void func_002D59F8(Path_2d59f8 *path) {
    s32 i, step;

    path->total = 0.0f;
    for (i = 0; i < path->count; i++) {
        const ps2_u128 *from, *to, *leave, *arrive;
        ps2_u128 last, here;
        f32 t = 0.1f;

        SEGMENT_2d59f8(path, i).length = 0.0f;
        from = &((const ps2_u128 *)PS2_PTR(path->points))[i];
        leave = &((const ps2_u128 *)PS2_PTR(path->controls))[i * 2];
        arrive = &((const ps2_u128 *)PS2_PTR(path->controls))[i * 2 + 1];
        to = &((const ps2_u128 *)PS2_PTR(path->points))[i + 1];
        last = *from;
        for (step = 0; step < 9; step++) {
            f32 u = 1.0f - t;
            f32 tt = t * t;
            f32 uu = u * u;
            ps2_u128 p3 = scaled_2d59f8(*to, t * tt);
            ps2_u128 p0 = scaled_2d59f8(*from, u * uu);
            ps2_u128 p1 = scaled_2d59f8(*leave, t * (uu * 3.0f));
            ps2_u128 p2 = scaled_2d59f8(*arrive, tt * (u * 3.0f));
            here = p0;
            add_2d59f8(&here, p1);
            add_2d59f8(&here, p2);
            add_2d59f8(&here, p3);
            SEGMENT_2d59f8(path, i).length += distance_squared_2d59f8(here, last);
            last = copy_2d59f8(here);
            t += 0.1f;
        }
        SEGMENT_2d59f8(path, i).length += distance_squared_2d59f8(*to, last);
        SEGMENT_2d59f8(path, i).start = path->total;
        path->total += SEGMENT_2d59f8(path, i).length;
    }
}
