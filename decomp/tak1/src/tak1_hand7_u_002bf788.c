#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002bf788(s32);

#define FLAGS(n) (*(u64 *)PS2_PTR((n) + 0xd8))
#define S32AT(n, o) (*(s32 *)PS2_PTR((n) + (o)))
#define FLAG_WORLD_DIRTY 0x10000000000ULL
#define FLAG_LOCAL_IDENTITY 0x20000000000ULL

/* Each row is the one above it rotated by a lane: vf0 = (0,0,0,1). */
static __inline__ void mtx_identity(ps2_u128 *m) {
    ps2_u128 z, y, x;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    m[0] = x;
}

/* Reset the local matrix of a frame and of its child (+0xc8) and sibling (+0xcc) frames to identity. */
void func_002BF788(s32 node) {
    if (node != 0 && !(FLAGS(node) & FLAG_LOCAL_IDENTITY)) {
        mtx_identity((ps2_u128 *)PS2_PTR(node + 0x40));
        FLAGS(node) |= FLAG_LOCAL_IDENTITY;
        FLAGS(node) |= FLAG_WORLD_DIRTY;
    }
    if (S32AT(node, 0xc8) != 0) av1_fn_002bf788(S32AT(node, 0xc8));
    if (S32AT(node, 0xcc) != 0) av1_fn_002bf788(S32AT(node, 0xcc));
}
