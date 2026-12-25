#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 script, s32 ctx);
extern void av1_fn_002bdfe0(s32 script, s32 ctx, f32 value);
extern void av1_fn_0032b848(s32 self, ps2_u128 *in, ps2_u128 *out);

/* Script call context; the object it runs on. */
typedef struct {
    u8 pad_00[0xc8];
    s32 object;
} Script;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* Script function: pops a vector (z first), passes it through the object's 0x32b848 and pushes the result. */
void func_00303618(s32 script, s32 ctx) {
    ps2_u128 in;
    ps2_u128 out;

    PS2_VU0J_SETI_K(z, in, av1_fn_002be0f8(script, ctx));
    PS2_VU0J_SETI_K(y, in, av1_fn_002be0f8(script, ctx));
    PS2_VU0J_SETI_K(x, in, av1_fn_002be0f8(script, ctx));
    av1_fn_0032b848(((Script *)PS2_PTR(script))->object, &in, &out);
    av1_fn_002bdfe0(script, ctx, vec_x(out));
    av1_fn_002bdfe0(script, ctx, vec_y(out));
    av1_fn_002bdfe0(script, ctx, vec_z(out));
}
