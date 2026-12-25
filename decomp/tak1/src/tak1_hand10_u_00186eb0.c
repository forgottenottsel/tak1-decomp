#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x504];
    f32 animTime; /* 0x554 */
    u8 pad558[0x10];
    u8 ready; /* 0x568 */
    u8 pad569[0x87];
    s32 route; /* 0x5f0 */
    u8 pad5f4[0x1bc];
    f32 attackRange; /* 0x7b0 */
    f32 chaseRange; /* 0x7b4 */
    u8 pad7b8[0x8];
    f32 minHomeDistance; /* 0x7c0 */
    u8 pad7c4[0x4];
    s32 kind; /* 0x7c8 */
    f32 playerDistance; /* 0x7cc */
    f32 homeDistance; /* 0x7d0 */
    u8 pad7d4[0x18];
    f32 attackDelay; /* 0x7ec */
    f32 thinkDelay; /* 0x7f0 */
    u8 pad7f4[0x22];
    u8 fuseLit; /* 0x816 */
    u8 pad817[0x5];
    f32 closeRange; /* 0x81c */
    u8 pad820[0x4];
    f32 lookAhead; /* 0x824 */
    u8 pad828[0x4];
    f32 chaseSpeed; /* 0x82c */
    u8 pad830[0x10];
    ps2_u128 home; /* 0x840 */
    u8 pad850[0x20];
    ps2_u128 target; /* 0x870 */
} Gremlin_186eb0;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
} Player_186eb0;

extern u8 av1_g_0042cdf0[8]; /* random number generator */
extern s32 av1_fn_001847e8(s32 self, s32 state);
extern s32 av1_fn_00186128(s32 self);
extern s32 av1_fn_00186498(s32 self);
extern s32 av1_fn_00186510(s32 self, f32 seconds);
extern ps2_u128 av1_fn_00186e50(s32 self, f32 seconds);
extern s32 av1_fn_00187cc8(s32 self);
extern s32 av1_fn_001c1950(ps2_u128 position);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern void av1_fn_0030c308(s32 self, s32 a);
extern void av1_fn_00311710(s32 self, f32 seconds);
extern s32 av1_fn_0031ee90(s32 route);
extern void av1_fn_00329e40(s32 self, const ps2_u128 *target, f32 speed, f32 height);

static __inline__ ps2_u128 minus_186eb0(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ f32 dot_186eb0(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_V3(mul, xyzw, a, a, b);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_T(acc, a);
    PS2_VU0J_MADDZK_T(one, one, acc, a);
    PS2_MMI_W0_F(r, one);
    return r;
}

static __inline__ void set_y_186eb0(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }

/* v at the height of `from`. */
static __inline__ ps2_u128 at_height_186eb0(ps2_u128 v, ps2_u128 from) {
    PS2_VU0J_VBCK_VF0(add, y, y, v, from);
    return v;
}

/* Chase step: attacks when it can, gives up when lured too far away, otherwise runs after the player. */
void func_00186EB0(s32 object, f32 seconds) {
    Gremlin_186eb0 *self = (Gremlin_186eb0 *)PS2_PTR(object);
    s32 moving;

    av1_fn_001c1950(self->position);
    if (!av1_fn_00186510(object, seconds)) return;
    if (av1_fn_00187cc8(object)) {
        av1_fn_001847e8(object, 4);
        return;
    }
    if (self->playerDistance < self->attackRange && self->attackDelay <= 0.0f && (self->ready || self->kind == 2) && self->kind != 3) {
        if (!av1_fn_00186128(object)) return;
    }
    if (self->kind == 0 && self->thinkDelay <= 0.0f) {
        self->thinkDelay = 1.0f;
        if (av1_fn_002c5f90(av1_g_0042cdf0, 0.0f, 1.0f) < 0.2f) {
            if (av1_fn_00186128(object)) return;
        }
    }
    if (!self->fuseLit) {
        if (self->homeDistance > self->minHomeDistance * 1.1f && self->playerDistance > self->closeRange) {
            ps2_u128 step = minus_186eb0(av1_fn_00186e50(object, self->lookAhead), self->position);
            ps2_u128 homeward = minus_186eb0(self->home, self->position);
            set_y_186eb0(&homeward, 0.0f);
            if (dot_186eb0(step, homeward) < 0.0f) {
                av1_fn_001847e8(object, 4);
                return;
            }
        }
        if (self->playerDistance > self->chaseRange * 1.2f) {
            av1_fn_001847e8(object, 4);
            return;
        }
    }
    if (self->playerDistance < self->attackRange || self->animTime < 0.01f || self->kind == 3) {
        self->target = ((const Player_186eb0 *)PS2_PTR(av1_fn_001c1950(self->position)))->position;
    } else {
        self->target = av1_fn_00186e50(object, self->lookAhead);
    }
    if (self->kind == 2) self->target = at_height_186eb0(self->target, self->position);
    moving = 1;
    if (self->animTime > 0.01f && self->kind != 2) moving = av1_fn_0031ee90(self->route);
    if (moving == 3) {
        self->animTime = 0.0f;
        av1_fn_0030c308(object, 0);
        if (av1_fn_00186498(object)) {
            ps2_u128 target;
            av1_fn_001847e8(object, 4);
            target = ((const Player_186eb0 *)PS2_PTR(av1_fn_001c1950(self->position)))->position;
            av1_fn_00329e40(object, &target, 3.14159f, 0.0f);
        }
    } else if (moving) {
        if (self->kind != 2) av1_fn_0030c308(object, 0);
        av1_fn_00329e40(object, &self->target, self->chaseSpeed, 0.0f);
        av1_fn_00311710(object, self->animTime);
    }
}
