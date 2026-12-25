#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Actor;
typedef struct {
    u8 pad000[0x20];
    ps2_u128 view;   /* 0x020 */
    u8 pad030[0x420];
    s32 target;      /* 0x450 */
} Camera;

/* Numbers for the vector unit: the value is in lane x. */
static __inline__ ps2_u128 number(f32 x) { ps2_u128 n; PS2_VU0J_QMTC2(n, x); return n; }
static __inline__ ps2_u128 y_plus(ps2_u128 v, ps2_u128 n) { PS2_VU0J_VBC(add, y, x, n, n, v); return n; }
static __inline__ ps2_u128 z_minus(ps2_u128 v, ps2_u128 n) {
    PS2_VU0J_VBC(sub, x, z, n, v, n);
    PS2_VU0J_VBC_VF0(add, z, x, n, n);
    return n;
}
static __inline__ void set_y(ps2_u128 *v, ps2_u128 n) { PS2_VU0J_VBCK_VF0(add, x, y, *v, n); }
static __inline__ void set_z(ps2_u128 *v, ps2_u128 n) { PS2_VU0J_VBCK_VF0(add, x, z, *v, n); }

/* Puts the view two in front of the target and one above it. */
void func_001B1480(Camera *camera) {
    if (camera->target == 0) return;
    camera->view = ((const Actor *)PS2_PTR(camera->target))->position;
    set_z(&camera->view, z_minus(camera->view, number(2.0f)));
    set_y(&camera->view, y_plus(camera->view, number(1.0f)));
}
