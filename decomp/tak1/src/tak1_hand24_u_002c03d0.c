#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    ps2_u128 row[4];
} Mtx;

typedef struct {
    s32 follow;          /* 0x00 */
    u8 kind;             /* 0x04 */
    u8 bits;             /* 0x05 */
    u8 pad_06[2];
} FrameParts;

typedef union {
    u64 flags;
    FrameParts parts;
} FrameState;

typedef struct {
    Mtx world;           /* 0x00 */
    Mtx local;           /* 0x40 */
    u8 pad_80[0x40];
    s32 parent;          /* 0xc0: Frame */
    u8 pad_c4[4];
    s32 child;           /* 0xc8 */
    s32 sibling;         /* 0xcc */
    u8 pad_d0[8];
    FrameState state;    /* 0xd8 */
} Frame;

typedef struct {
    u8 pad_00[0x80];
    s32 frames_updated;  /* 0x80 */
} Statistics;

#define FRAME_MOVED (1ULL << 40)
#define KIND_FIXED 0x20
#define STATISTICS ((Statistics *)(void *)av1_g_00441020)

extern u8 av1_g_00441020[];
extern void av1_fn_002bfa30(void *frame);

/* out = local * parent */
static __inline__ void mtx_mul(Mtx *out, const Mtx *local, const Mtx *parent) {
    ps2_u128 l0 = local->row[0], l1 = local->row[1], l2 = local->row[2], l3 = local->row[3];
    ps2_u128 p0 = parent->row[0], p1 = parent->row[1], p2 = parent->row[2], p3 = parent->row[3];
    PS2_VU0J_MATMUL_ROW_IP_V(l0, p0, p1, p2, p3);
    PS2_VU0J_MATMUL_ROW_IP_V(l1, p0, p1, p2, p3);
    PS2_VU0J_MATMUL_ROW_IP_V(l2, p0, p1, p2, p3);
    PS2_VU0J_MATMUL_ROW_IP_V(l3, p0, p1, p2, p3);
    out->row[0] = l0;
    out->row[1] = l1;
    out->row[2] = l2;
    out->row[3] = l3;
}

const Mtx *func_002C03D0(Frame *self);

/* Copies a matrix one element at a time. */
static __inline__ void mtx_copy(Mtx *out, const Mtx *in) {
    f32 *to = (f32 *)(void *)out;
    const f32 *from = (const f32 *)(const void *)in;
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
    to[4] = from[4];
    to[5] = from[5];
    to[6] = from[6];
    to[7] = from[7];
    to[8] = from[8];
    to[9] = from[9];
    to[10] = from[10];
    to[11] = from[11];
    to[12] = from[12];
    to[13] = from[13];
    to[14] = from[14];
    to[15] = from[15];
}

/* Brings a frame's world matrix up to date, after those above it. Returns the matrix. */
const Mtx *func_002C03D0(Frame *self) {
    if (self->state.flags & FRAME_MOVED) {
        if (self->parent != 0) {
            func_002C03D0((Frame *)PS2_PTR(self->parent));
            mtx_mul(&self->world, &self->local, &((const Frame *)PS2_PTR(self->parent))->world);
        } else {
            mtx_copy(&self->world, &self->local);
        }
        if (self->state.parts.kind != KIND_FIXED) {
            av1_fn_002bfa30(self);
        }
        self->state.flags &= ~FRAME_MOVED;
        STATISTICS->frames_updated++;
    }
    return &self->world;
}
