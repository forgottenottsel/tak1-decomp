#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[]; /* seconds per frame */
extern void av1_fn_002dd928(s32 self);
extern void av1_fn_002c2410(s32 fader, s16 time, s32 a2);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct {
    s32 data;
    s32 count;
} List;

typedef struct {
    ps2_u128 row[4];
} Mtx;

typedef struct {
    s32 part[64]; /* length is List.count */
} PartArray;

typedef struct {
    u8 pad_00[0xa4];
    s32 frame;
    u8 pad_a8[0x4d0];
    List parts;
} Object;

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

static __inline__ void mtx_scale(Mtx *mtx, f32 x, f32 y, f32 z) {
    Mtx scale;
    f32 *m = (f32 *)(void *)&scale;
    m[0] = x; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
    m[4] = 0.0f; m[5] = y; m[6] = 0.0f; m[7] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[10] = z; m[11] = 0.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    mtx_mul(mtx, mtx, &scale);
}

static __inline__ s32 list_count(const List *l) {
    return l->count;
}

/* Advances the parts' faders by the frame time and scales the frame's matrix to nothing. */
void func_00159DA0(s32 self) {
    s16 time = (s16)(s32)(av1_g_0043f9bc[0] * 300.0f + 0.5f);
    s32 i;

    av1_fn_002dd928(self);
    for (i = 0; i < list_count((const List *)PS2_PTR(self + 0x578)); i++) {
        if (time != 0) {
            s32 fader = S32_AT(((PartArray *)PS2_PTR(((Object *)PS2_PTR(self))->parts.data))->part[i], 0x174);
            if (fader != 0) {
                av1_fn_002c2410(fader, time, 1);
            }
        }
    }
    mtx_scale((Mtx *)PS2_PTR(((Object *)PS2_PTR(self))->frame + 0x10), 0.0f, 0.0f, 0.0f);
}
