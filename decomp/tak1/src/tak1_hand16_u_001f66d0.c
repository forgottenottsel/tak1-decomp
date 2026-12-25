#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x30]; ps2_u128 position; } Point;
typedef struct { u8 pad00[8]; s32 count; s32 points; } Track;
typedef struct { u8 pad000[0x4a0]; Track track; } Level;
typedef struct {
    u8 pad00[0x94];
    s16 segment;       /* 0x94 */
    u8 pad96[0xa];
    f32 distance;      /* 0xa0 */
    u8 pada4[8];
    s32 level;         /* 0xac */
    u8 padb0[0x14];
    f32 speed;         /* 0xc4 */
    u16 start_segment; /* 0xc8 */
    u8 padca[2];
    f32 start_distance; /* 0xcc */
} Follower;

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_FPU_MTC1(f, bits);
    return f;
}
static __inline__ const ps2_u128 *position_at(const Track *track, s32 i) { return &((const Point *)PS2_PTR(track->points))[i].position; }
static __inline__ s32 distance(const ps2_u128 *to, ps2_u128 from) { return vec_length(vec_sub(*to, from)); }
static __inline__ s32 segment_length(const Track *track, s32 i) { return distance(position_at(track, i), *position_at(track, i - 1)); }

/* Moves a follower backwards along its track, at most to the start of the first segment. */
void func_001F66D0(Follower *self, f32 step) {
    self->segment = self->start_segment;
    self->distance = self->start_distance - self->speed * step;
    while (self->distance < 0.0f) {
        f32 length;
        if (self->segment == 1) {
            self->distance = 0.0f;
            return;
        }
        self->segment--;
        length = as_float(segment_length(&((const Level *)PS2_PTR(self->level))->track, self->segment));
        self->distance += length;
    }
}
