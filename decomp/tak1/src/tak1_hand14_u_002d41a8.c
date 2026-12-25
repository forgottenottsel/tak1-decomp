#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042a1ec;
extern void av1_fn_00220980(s32 lock);
extern void av1_fn_00220ae0(s32 lock);
extern s32 av1_fn_002d5018(void *self, f32 time);

typedef struct {
    s32 origin;          /* 0x00: ps2_u128 */
    u8 pad_04[0xc];
    ps2_u128 velocity;   /* 0x10 */
    u8 pad_20[4];
    f32 start;           /* 0x24 */
    u8 pad_28[8];
} Segment;

typedef struct {
    u8 pad_00[0x24];
    s32 segments;        /* 0x24: Segment[] */
    u8 pad_28[8];
    ps2_u128 position;   /* 0x30 */
    u8 pad_40[4];
    f32 time;            /* 0x44: of position */
    u8 pad_48[0xc];
    s32 segment;         /* 0x54 */
} Path;

static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 factor) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

#define SEGMENTS(path) ((const Segment *)PS2_PTR((path)->segments))

static __inline__ ps2_u128 path_position(const Path *path, s32 i, f32 time) {
    return vec_add(*(const ps2_u128 *)PS2_PTR(SEGMENTS(path)[i].origin),
                   vec_scaled(SEGMENTS(path)[i].velocity, time - SEGMENTS(path)[i].start));
}

/* Position on the path at a time; the last answer is kept. */
ps2_u128 func_002D41A8(Path *self, f32 time) {
    av1_fn_00220980(av1_gp_0042a1ec);
    if (self->time != time) {
        s32 i = av1_fn_002d5018(self, time);
        self->time = time;
        self->segment = i;
        self->position = path_position(self, i, time);
    }
    av1_fn_00220ae0(av1_gp_0042a1ec);
    return self->position;
}
