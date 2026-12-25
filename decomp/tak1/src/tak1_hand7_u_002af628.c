#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Distance between two points, returned as float bits. */
static __inline__ s32 vec_dist(const ps2_u128 *a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, *a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    PS2_FPU_MTC1(sq, dot);
    PS2_FPU_SQRT_S(sq, sq);
    return ((union { f32 f; s32 i; }){sq}).i;
}

typedef struct Bin_2af628 {
    u8 pad000[2240];
    ps2_u128 eye;    /* 0x8c0 */
    u8 pad8d0[12];
    s32 count[8];    /* 0x8dc: depth slots per list */
    f32 step[8];     /* 0x8fc: depth of one slot */
} Bin_2af628;

typedef struct Lists_2af628 {
    u8 pad00[52];
    s32 bin;         /* 0x34 */
    u8 pad38[8];
    s32 slot[8];     /* 0x40: address of the slot heads, per list */
} Lists_2af628;

typedef struct Model_2af628 {
    u16 id;
    u16 flags;       /* 0x02: 0x8000 = draw a bit further away */
    u8 pad04[12];
    f32 m[16];       /* 0x10 */
} Model_2af628;

typedef struct Item_2af628 {
    u8 pad00[16];
    s32 next;        /* 0x10 */
} Item_2af628;

extern u8 av1_g_00440f30[];

#define LISTS ((Lists_2af628 *)av1_g_00440f30)
#define BIN ((Bin_2af628 *)PS2_PTR(LISTS->bin))
#define HEAD(k) (((s32 *)PS2_PTR(LISTS->slot[list]))[k])

static __inline__ ps2_u128 mtx_pos(const f32 *m) {
    return vec_make(m[12], m[13], m[14]);
}

/* Adds an item to draw list `list`, in the slot for its distance from the eye. */
void func_002AF628(Item_2af628 *item, Model_2af628 *model, s32 list) {
    s32 count = BIN->count[list];
    if (count == 1) {
        item->next = HEAD(0);
        HEAD(0) = PS2_ADDR(item);
    } else {
        f32 d;
        s32 k;
        PS2_FPU_MTC1(d, vec_dist(&BIN->eye, mtx_pos(model->m)));
        if (model->flags & 0x8000) d += 1.0f;
        d /= BIN->step[list];
        k = (s32)d;
        if (k >= count) k = count - 1;
        item->next = HEAD(k);
        HEAD(k) = PS2_ADDR(item);
    }
}
