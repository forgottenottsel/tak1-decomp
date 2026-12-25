#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 rd, s32 ctx);
extern s32 av1_fn_00182390(s32 world, ps2_u128 pos, s32 owner, f32 radius);
extern void av1_fn_002bdf98(s32 rd, s32 ctx, s32 obj);
extern s32 av1_fn_002be098(void);
extern s32 av1_g_0042c820;
extern s32 av1_g_0042c824;

#define W_179108(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define ISA_179108(o) ((W_179108(o, 0) & av1_g_0042c824) == av1_g_0042c820)

/* Reads a position and radius from the stream, spawns the object and links it to the reader's owner. */
void func_00179108(s32 rd, s32 ctx) {
    s32 world = av1_fn_002be098();
    ps2_u128 pos[4]; /* pos[0] is never initialised; each step builds the next copy */
    f32 radius;
    f32 f;
    ps2_u128 v;
    s32 owner;
    s32 id;
    s32 obj;

#if !defined(__mips__)
    pos[0] = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(rd, ctx);
    v = PS2_LQ(&pos[0]);
    PS2_VU0J_SETI_K(x, v, f);
    PS2_SQ(&pos[1], v);
    f = av1_fn_002be0f8(rd, ctx);
    v = PS2_LQ(&pos[1]);
    PS2_VU0J_SETI_K(y, v, f);
    PS2_SQ(&pos[2], v);
    f = av1_fn_002be0f8(rd, ctx);
    v = PS2_LQ(&pos[2]);
    PS2_VU0J_SETI_K(z, v, f);
    PS2_SQ(&pos[3], v);
    radius = av1_fn_002be0f8(rd, ctx);
    owner = W_179108(rd, 0xc8);
    id = -1;
    if (owner != 0 && ISA_179108(owner)) {
        id = W_179108(owner, 0x498);
    }
    obj = av1_fn_00182390(world, pos[3], id, radius);
    if (owner != 0 && ISA_179108(owner)) {
        *(u16 *)PS2_PTR(W_179108(obj, 0xa4) + 0x9a) |= *(u16 *)PS2_PTR(W_179108(owner, 0xa4) + 0x9a);
    }
    av1_fn_002bdf98(rd, ctx, obj);
}
