#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xc0]; s16 set_size_delta; s16 padc2; s32 set_size; } Methods;
typedef struct { u8 pad000[0x1a0]; s32 methods; } Object;

extern const f32 av1_g_0042b844; /* two pi */
extern const f32 av1_gp_00421540; /* 0.75 */
extern f32 av1_g_0043f9bc[];     /* the length of this frame */
extern f32 av1_g_00434be0[];     /* where each one is in its pulse */
extern s32 av1_g_00434b90[];     /* the objects */

/* From the VU0 micro program at 0x88. */
static __inline__ f32 sine(f32 a) { f32 r; PS2_VU0J_MICRO1(r, 0x88, a); return r; }
static __inline__ f32 magnitude(f32 v) { f32 r; PS2_FPU_ABS_S(r, v); return r; }
static __inline__ void set_size(s32 address, f32 x, f32 y) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Object *)PS2_PTR(address))->methods);
    PS2_CALLFN(void, (s32, f32, f32), methods->set_size)(address + methods->set_size_delta, x, y);
}

/* Lets an object swell and shrink one and a half times a second. */
void func_0011F1B8(s32 i) {
    f32 size;
    av1_g_00434be0[i] += av1_g_0042b844 * (av1_g_0043f9bc[0] * 1.5f);
    size = (magnitude(sine(av1_g_00434be0[i]) * 0.25f) + 1.1f) * av1_gp_00421540;
    set_size(av1_g_00434b90[i], size, size);
}
