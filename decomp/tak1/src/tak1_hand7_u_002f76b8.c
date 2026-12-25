#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 child;
    s32 pad[7];
    ps2_u128 min;
    ps2_u128 max;
} BoundsNode;

static __inline__ ps2_u128 vmin_(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(mini, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vmax_(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(max, xyzw, r, a, b);
    return r;
}

/* Grows [lo, hi] by the bounds of a node and its children; `have_box` is 0 while lo and hi are still unset. */
void func_002F76B8(BoundsNode *node, ps2_u128 *lo, ps2_u128 *hi, s32 have_box) {
    if (node->child != 0) {
        func_002F76B8((BoundsNode *)PS2_PTR(node->child), lo, hi, have_box);
        have_box = 1;
    }
    if (have_box) {
        *lo = vmin_(*lo, node->min);
        *hi = vmax_(*hi, node->max);
    } else {
        *lo = node->min;
        *hi = node->max;
    }
}
