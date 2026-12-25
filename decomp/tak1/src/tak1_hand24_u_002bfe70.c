#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    ps2_u128 row[4];
} Mtx;

typedef struct {
    u8 pad_00[0xce];
    u8 per_axis;         /* 0xce */
} Follow;

typedef struct {
    s32 follow;          /* 0x00: Follow */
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
    s32 parent;          /* 0xc0: Mtx */
    u8 pad_c4[4];
    s32 child;           /* 0xc8: Frame */
    s32 sibling;         /* 0xcc: Frame */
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
extern void av1_fn_002bffa0(void *frame);

void func_002BFE70(Frame *self);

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

/* Brings the world matrices of a frame, its children and its siblings up to date. */
void func_002BFE70(Frame *self) {
    if (((const Follow *)PS2_PTR(self->state.parts.follow))->per_axis != 0) {
        av1_fn_002bffa0(self);
    }
    if (self->state.flags & FRAME_MOVED) {
        mtx_mul(&self->world, &self->local, (const Mtx *)PS2_PTR(self->parent));
        if (self->state.parts.kind != KIND_FIXED) {
            av1_fn_002bfa30(self);
        }
        self->state.flags &= ~FRAME_MOVED;
        STATISTICS->frames_updated++;
    }
    if (self->child != 0) {
        func_002BFE70((Frame *)PS2_PTR(self->child));
    }
    if (self->sibling != 0) {
        func_002BFE70((Frame *)PS2_PTR(self->sibling));
    }
}
