#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x74];
    u8 sound[0x10]; /* 0x0c4 */
    u8 pad0d4[0x480];
    f32 animTime; /* 0x554 */
    u8 pad558[0x98];
    s32 route; /* 0x5f0 */
    u8 pad5f4[0x1bc];
    f32 attackRange; /* 0x7b0 */
    u8 pad7b4[0x14];
    s32 kind; /* 0x7c8 */
    f32 playerDistance; /* 0x7cc */
    u8 pad7d0[0x1c];
    f32 attackDelay; /* 0x7ec */
    u8 pad7f0[0x4];
    f32 throwDelay; /* 0x7f4 */
    u8 pad7f8[0x4];
    f32 fuse; /* 0x7fc */
    u8 pad800[0x9];
    u8 armed; /* 0x809 */
    u8 pad80a[0xc];
    u8 fuseLit; /* 0x816 */
    u8 pad817[0x9];
    f32 attackTime; /* 0x820 */
    u8 pad824[0xc4];
    s32 fuseEffect; /* 0x8e8 */
    s32 smokeEffect; /* 0x8ec */
} Gremlin_186128;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x2dc];
    s32 mount;         /* 0x32c */
} Player_186128;

extern s32 av1_g_0042cdf0[2];
extern s32 av1_g_003e2890[][2]; /* per kind; [1] is nonzero when it can attack */
extern const char av1_g_003f9a70[];
extern const char av1_g_003f9a88[];
extern s32 av1_fn_00183e00(s32 self);
extern void av1_fn_001847e8(s32 self, s32 state);
extern void av1_fn_00185ef8(s32 self);
extern ps2_u128 av1_fn_00186e50(s32 self, f32 seconds);
extern s32 av1_fn_00187cc8(s32 self);
extern s32 av1_fn_00187d68(s32 self, s32 player);
extern void av1_fn_00189ad8(s32 self, s32 a);
extern s32 av1_fn_001c1950(ps2_u128 position);
extern void av1_fn_0029d018(s32 effect, s32 on);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern void av1_fn_002dccf0(s32 self, s32 event, s32 a, s32 b, s32 c);
extern void av1_fn_002de9f0(void *sound, const char *name);
extern void av1_fn_0030c308(s32 self, s32 a);
extern s32 av1_fn_00320b28(s32 route, const ps2_u128 *direction);

static __inline__ ps2_u128 minus_186128(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ f32 lane_y_186128(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 magnitude_186128(f32 f) { f32 r; PS2_FPU_ABS_S(r, f); return r; }

/* Starts the attack its kind of gremlin uses on the player; true when it did not commit to a charge. */
s32 func_00186128(s32 object) {
    Gremlin_186128 *self = (Gremlin_186128 *)PS2_PTR(object);
    s32 playerObject;
    const Player_186128 *player;
    s32 idle;

    if (av1_fn_00187cc8(object)) return 1;
    idle = 1;
    playerObject = av1_fn_001c1950(self->position);
    player = (const Player_186128 *)PS2_PTR(playerObject);

    if (self->armed || self->kind == 3) {
        if (self->kind == 3) {
            self->throwDelay = 3.0f;
            av1_fn_00189ad8(object, 0);
        }
        av1_fn_001847e8(object, 2);
        idle = 0;
    } else if (self->kind == 0) {
        s32 always = 0;
        ps2_u128 step = minus_186128(av1_fn_00186e50(object, self->attackTime + self->attackTime), self->position);
        s32 charge;
        if (player->mount == 3) {
            charge = 0;
        } else {
            charge = 1;
        }
        if (!av1_fn_00187d68(object, playerObject) || av1_fn_00187cc8(object)) charge = 0;
        if (self->playerDistance < 2.0f) charge = 0;
        if (magnitude_186128(lane_y_186128(step)) > 0.25f) charge = 0;
        if (self->playerDistance > self->attackRange || self->kind == 1) always = 1;
        if (self->kind == 1) charge = 1;
        if (always || (charge && av1_fn_002c5f90(av1_g_0042cdf0, 0.0f, 1.0f) < 0.1f)) {
            if (charge) {
                av1_fn_0030c308(object, 0);
                idle = 0;
                av1_fn_001847e8(object, 2);
                av1_fn_00185ef8(object);
            }
        } else {
            self->animTime = self->attackTime;
            if (av1_g_003e2890[self->kind][1]) av1_fn_002dccf0(object, 0x100, 0, 0, 1);
        }
    } else if (self->kind == 2) {
        self->animTime = self->attackTime;
        av1_fn_002dccf0(object, 0x800, 0, 0, 0);
    } else if (self->kind == 1) {
        if (!self->fuseLit) {
            ps2_u128 direction = minus_186128(player->position, self->position);
            if (!av1_fn_00320b28(self->route, &direction)) {
                self->fuseLit = 1;
                self->fuse = 1.5f;
                av1_fn_0029d018(self->fuseEffect, 1);
                av1_fn_0029d018(self->smokeEffect, 1);
                self->animTime = self->attackTime;
                av1_fn_002de9f0(self->sound, av1_g_003f9a70);
                av1_fn_002de9f0(self->sound, av1_g_003f9a88);
            }
        }
    }

    if (self->kind == 1) {
        self->attackDelay = 0.5f;
    } else if (self->kind == 3 && self->armed) {
        if (av1_fn_00183e00(object)) {
            self->attackDelay = 4.0f;
        } else {
            self->attackDelay = 4.0f;
        }
    } else {
        self->attackDelay = 2.5f;
    }
    return idle;
}
