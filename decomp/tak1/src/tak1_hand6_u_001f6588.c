#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Distance between two points, returned as float bits. */
static __inline__ s32 vec_dist(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(dot, d);
    PS2_FPU_MTC1(sq, dot);
    PS2_FPU_SQRT_S(sq, sq);
    return ((union { f32 f; s32 i; }){sq}).i;
}

typedef struct Track_1f6588 {
    u8 pad00[8];
    s32 count;  /* 0x08 */
    s32 nodes;  /* 0x0c: 64-byte nodes, position at +48 */
} Track_1f6588;

typedef struct Path_1f6588 {
    u8 pad00[148];
    s16 seg;      /* 0x94 */
    u8 pad96[10];
    f32 pos;      /* 0xa0 */
    u8 pada4[8];
    s32 track;    /* 0xac */
    u8 padb0[20];
    f32 speed;    /* 0xc4 */
    u16 startSeg; /* 0xc8 */
    u16 padca;
    f32 startPos; /* 0xcc */
    u8 done;      /* 0xd0 */
} Path_1f6588;

/* Position of a track node. */
static __inline__ ps2_u128 *node_pos(const Track_1f6588 *t, s32 i) {
    return (ps2_u128 *)PS2_PTR(t->nodes + i * 64 + 48);
}

static __inline__ s32 seg_len(const Track_1f6588 *t, s32 i) {
    return vec_dist(node_pos(t, i), node_pos(t, i - 1));
}

/* Steps along the track by speed * t, wrapping to the start position past the last segment. */
void func_001F6588(Path_1f6588 *p, f32 t) {
    Track_1f6588 *track = (Track_1f6588 *)PS2_PTR(p->track + 1184);
    f32 len;
    p->seg = p->startSeg;
    p->pos = p->startPos - p->speed * t;
    PS2_FPU_MTC1(len, seg_len(track, p->seg));
    while (len < p->pos) {
        if (!(p->seg < track->count - 1)) {
            p->done = 1;
            p->seg = p->startSeg;
            p->pos = p->startPos;
            return;
        }
        p->pos -= len;
        p->seg++;
        PS2_FPU_MTC1(len, seg_len(track, p->seg));
    }
}
