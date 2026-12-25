#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Body;
typedef struct { u8 pad00[0xc8]; s32 body; } Script;
typedef struct { u8 pad000[0x8c0]; ps2_u128 position; } Player;

extern s32 av1_fn_002ae140(s32 which);
extern s32 av1_fn_002ae188(s32 player, s32 which);
extern void av1_fn_002bdfe0(void *self, void *context, f32 number);
extern f32 av1_g_0042b170[];

static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 one, sq;
    f32 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, sq, v, v);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_T(acc, sq);
    PS2_VU0J_MADDZK_T(sq, one, acc, sq);
    PS2_VU0J_QMFC2(r, sq);
    return r;
}
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

/* Script function: the squared distance to the nearest player. */
void func_003020B0(Script *self, void *context) {
    const Body *body = (const Body *)PS2_PTR(self->body);
    f32 nearest = av1_g_0042b170[0];
    s32 player;

    for (player = av1_fn_002ae140(0); player; player = av1_fn_002ae188(player, 0)) {
        f32 distance = length_squared(minus(((const Player *)PS2_PTR(player))->position, body->position));
        if (distance < nearest) nearest = distance;
    }
    av1_fn_002bdfe0(self, context, nearest);
}
