#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad00[0xc8]; s32 owner; } Script;

extern f32 av1_fn_002be0f8(const void *script, s32 index);
extern s32 av1_fn_00158420(s32 actor, s32 state);
extern s32 av1_fn_00183e00(s32 actor);
extern void av1_fn_001584a8(s32 actor, const f32 *position, s32 how, f32 seconds);
extern void av1_fn_00183e30(s32 actor, ps2_u128 position, f32 seconds);

/* A vector that need not be aligned. The PS2 loads the two quadwords around it and shifts; the PC just copies it. */
static __inline__ ps2_u128 load_vector(const Vec3 *at) {
#if defined(__mips__)
    const ps2_u128 *q = (const ps2_u128 *)(const void *)at;
    ps2_u128 low, high, v;
    PS2_MMI_MTSAB_SA(at, 0);
    low = q[0];
    high = q[1];
    PS2_MMI_QFSRV_SA(v, high, low);
#else
    ps2_u128 v = PS2_U128_ZERO;
    memcpy(&v, at, sizeof(*at));
#endif
    return v;
}

/* Script command: sends the owner to a position within the given time. */
void func_00179048(const Script *script, s32 index) {
    Vec3 position;
    f32 seconds = av1_fn_002be0f8(script, index);
    s32 owner;

    position.x = av1_fn_002be0f8(script, index);
    position.y = av1_fn_002be0f8(script, index);
    position.z = av1_fn_002be0f8(script, index);
    owner = script->owner;
    if (av1_fn_00183e00(owner) != 0) {
        av1_fn_00183e30(owner, load_vector(&position), seconds);
    } else {
        av1_fn_00158420(owner, 25);
        av1_fn_001584a8(owner, &position.x, 0, seconds);
    }
}
