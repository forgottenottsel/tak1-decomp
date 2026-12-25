#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002d3510(void *self, s32 a1, void *verts, s32 count, s32 kind, s32 a5);
extern void *av1_fn_0021d208(s32 size);
extern u8 av1_g_004127d8[];
extern const f32 av1_g_0042a2c4[];

typedef struct Path_2d57e8 {
    s32 pad00[3];
    s32 flags;        /* 0x0c */
    s32 pad10;
    s32 vtable;       /* 0x14 */
    s32 pad18[18];
    s32 count;        /* 0x60 */
    s32 tangents;     /* 0x64 */
    s32 unk68;
    f32 nearest;      /* 0x6c */
    s32 unk70[5];
} Path_2d57e8;

#define TANGENT(p, i) (((ps2_u128 *)PS2_PTR((p)->tangents))[i])

/* Constructs a bezier path of `count` points: base part, then the two inner control points of each piece. */
Path_2d57e8 *func_002D57E8(Path_2d57e8 *self, s32 a1, ps2_u128 *points, s32 count, s32 a4) {
    s32 n;
    s32 i;
    s32 left;
    ps2_u128 *inner;
    av1_fn_002d3510(self, a1, points, count, 3, a4);
    self->vtable = PS2_ADDR(av1_g_004127d8);
    n = (count - 1) / 3 * 2;
    self->count = n;
    inner = av1_fn_0021d208(n * 16);
    for (left = n - 1; left != -1; left--) {
    }
    self->tangents = PS2_ADDR(inner);
    self->flags |= 16;
    for (i = 0; i < self->count; i += 2) {
        ps2_u128 *piece = &points[i / 2 * 3];
        TANGENT(self, i) = piece[1];
        TANGENT(self, i + 1) = piece[2];
    }
    self->unk68 = 0;
    self->nearest = av1_g_0042a2c4[0];
    self->unk70[0] = 0;
    self->unk70[1] = 0;
    self->unk70[2] = 0;
    self->unk70[3] = 0;
    self->unk70[4] = 0;
    return self;
}
