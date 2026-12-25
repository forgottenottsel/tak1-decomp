#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad00[0x40];
    ps2_u128 position; /* 0x40 */
} Object;
typedef struct {
    u8 pad00[0x74];
    s32 modes[1];      /* 0x74: the list of its modes starts here */
} Camera;

enum { SCRIPT_CAMERA = 13 };

extern "C" {
extern s32 av1_gp_00421f38;                         /* the game */
extern s32 av1_g_0042820c;                          /* the camera */
extern s32 av1_fn_002be098(s32 script, s32 stack);  /* pops a number or an address */
extern s32 av1_fn_00226b80(s32 modes, s32 number);  /* finds a mode */
extern void av1_fn_001b3588(s32 mode, s32 kind);
extern void av1_fn_001b3750(s32 mode);
extern void av1_fn_001b3860(s32 mode, ps2_u128 position);
extern void av1_fn_001b38d0(s32 mode, ps2_u128 target);
extern void av1_fn_00136e80(s32 game, s32 on);
}

static __inline__ ps2_u128 load(const Vec3 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}

/* Script: places the camera at a point and turns it to an object, or gives it back. The first argument popped
 * tells whether the game is switched over with it. */
extern "C" void func_0016C8A0(s32 script, s32 stack) {
    bool switches_game = av1_fn_002be098(script, stack) == 1;
    s32 object = av1_fn_002be098(script, stack);
    s32 place = av1_fn_002be098(script, stack);
    s32 on = av1_fn_002be098(script, stack);
    s32 mode = av1_fn_00226b80(PS2_ADDR(((Camera *)PS2_PTR(av1_g_0042820c))->modes), SCRIPT_CAMERA);

    if (on != 0) {
        av1_fn_001b3588(mode, 4);
        av1_fn_001b3860(mode, load((const Vec3 *)PS2_PTR(place)));
        av1_fn_001b38d0(mode, ((const Object *)PS2_PTR(object))->position);
        if (switches_game) av1_fn_00136e80(av1_gp_00421f38, 0);
    } else {
        av1_fn_001b3750(mode);
        if (switches_game) av1_fn_00136e80(av1_gp_00421f38, 1);
    }
}
