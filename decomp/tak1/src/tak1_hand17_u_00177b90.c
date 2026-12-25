#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xd0]; char name[1]; } Script;

extern u8 av1_g_00444350[];         /* all the named places */
extern const char av1_g_00424050[]; /* "%s_stop%d" */
extern s32 av1_fn_002be098(const void *script, s32 index);
extern void av1_fn_002bdfe0(const void *script, s32 index, f32 value);
extern s32 av1_fn_002c4f20(void *places, const char *name, s32);
extern s32 av1_fn_003821d0(char *out, const char *format, ...);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 load_vector(const ps2_u128 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }

/* Script command: where the last stop of this thing is, counting down from the given number; -1, -1, -1 when it has none. */
void func_00177B90(const Script *script, s32 index) {
    const char *thing = script->name;
    char name[64];
    ps2_u128 position;
    s32 stop = av1_fn_002be098(script, index);

    position = vector(-1.0f, -1.0f, -1.0f);
    for (; stop > 0; stop--) {
        s32 place;
        av1_fn_003821d0(name, av1_g_00424050, thing, stop);
        place = av1_fn_002c4f20(av1_g_00444350, name, 0);
        if (place != 0) {
            position = load_vector((const ps2_u128 *)PS2_PTR(place));
            break;
        }
    }
    av1_fn_002bdfe0(script, index, lane_x(position));
    av1_fn_002bdfe0(script, index, lane_y(position));
    av1_fn_002bdfe0(script, index, lane_z(position));
}
