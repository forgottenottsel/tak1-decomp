#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002f76b8(s32 child, s32 lo, s32 hi, s32 merge);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define QUAD_AT(p, o) PS2_PTR((p) + (o))

enum { NODE_CHILD = 0, NODE_MIN = 0x20, NODE_MAX = 0x30, NODE_NEXT = 0x190 };

/* *dst = component-wise mini/max of *dst and *src. */
#define COMBINE(op, dst, src) \
    { \
        ps2_u128 b_ = PS2_LQ(src); \
        ps2_u128 a_ = PS2_LQ(dst); \
        PS2_VU0J_V3(op, xyzw, a_, a_, b_); \
        PS2_SQ(dst, a_); \
    }

/* Grows the box [lo, hi] so that it also holds the node's own box. */
static __inline__ void merge_box(s32 node, s32 lo, s32 hi) {
    COMBINE(mini, QUAD_AT(lo, 0), QUAD_AT(node, NODE_MIN))
    COMBINE(max, QUAD_AT(hi, 0), QUAD_AT(node, NODE_MAX))
}

/* Bounding box of a node list and its children. Starts from [lo, hi] if `merge` is set, else from the first node. */
void func_002DBA68(s32 list, s32 lo, s32 hi, s32 merge) {
    s32 node = S32_AT(list, 0);
    if (node == 0)
        return;
    if (S32_AT(node, NODE_CHILD) != 0) {
        av1_fn_002f76b8(S32_AT(node, NODE_CHILD), lo, hi, merge);
        merge = 1;
    }
    if (merge) {
        merge_box(node, lo, hi);
    } else {
        PS2_SQ(QUAD_AT(lo, 0), PS2_LQ(QUAD_AT(node, NODE_MIN)));
        PS2_SQ(QUAD_AT(hi, 0), PS2_LQ(QUAD_AT(node, NODE_MAX)));
    }
    for (node = S32_AT(S32_AT(list, 0), NODE_NEXT); node != 0; node = S32_AT(node, NODE_NEXT)) {
        if (S32_AT(node, NODE_CHILD) != 0)
            av1_fn_002f76b8(S32_AT(node, NODE_CHILD), lo, hi, 1);
        merge_box(node, lo, hi);
    }
}
