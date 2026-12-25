#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x5f0];
    s32 walk; /* 0x5f0 */
} Actor;

typedef struct {
    u8 pad00[0xc8];
    s32 actor; /* 0xc8 */
} Script;

extern s32 av1_fn_002be098(void *script, s32 stack);
extern f32 av1_fn_002be0f8(void *script, s32 stack);
extern s32 av1_fn_0031d358(void *actor);
extern void av1_fn_0031ec20(s32 walk, s32 target, f32 speed, f32 k, s32 a, s32 b, s32 c, s32 d, f32 radius, s32 e, s32 f, s32 g, s32 h);
extern void av1_fn_0031eca8(s32 walk, f32 x, f32 z, f32 speed, f32 k, s32 a, s32 b, s32 c, s32 d, f32 radius, s32 e, s32 f, s32 g, s32 h);

/* Script call: walks the script's actor to an object, or to a place when no object is given. */
void func_00307868(Script *script, s32 stack) {
    s32 flag_h = av1_fn_002be098(script, stack) != 0;
    s32 flag_g = av1_fn_002be098(script, stack) != 0;
    s32 flag_f = av1_fn_002be098(script, stack) != 0;
    s32 flag_e = av1_fn_002be098(script, stack) != 0;
    f32 radius = av1_fn_002be0f8(script, stack);
    s32 flag_d = av1_fn_002be098(script, stack) != 0;
    s32 c = av1_fn_002be098(script, stack);
    s32 b = av1_fn_002be098(script, stack);
    s32 a = av1_fn_002be098(script, stack);
    f32 k = av1_fn_002be0f8(script, stack);
    f32 speed = av1_fn_002be0f8(script, stack);
    f32 z = av1_fn_002be0f8(script, stack);
    f32 x = av1_fn_002be0f8(script, stack);
    s32 target = av1_fn_002be098(script, stack);
    Actor *actor = (Actor *)PS2_PTR(script->actor);

    av1_fn_0031d358(actor);
    if (target) {
        s32 walk = actor->walk;

        av1_fn_0031ec20(walk, target, speed, k, a, b, c, flag_d, radius, flag_e, flag_f, flag_g, flag_h);
    } else {
        s32 walk = actor->walk;

        av1_fn_0031eca8(walk, x, z, speed, k, a, b, c, flag_d, radius, flag_e, flag_f, flag_g, flag_h);
    }
}
