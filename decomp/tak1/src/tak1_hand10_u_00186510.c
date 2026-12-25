#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x5a0];
    s32 route; /* 0x5f0 */
    u8 pad5f4[0x1bc];
    f32 attackRange; /* 0x7b0 */
    f32 chaseRange; /* 0x7b4 */
    f32 homeRange; /* 0x7b8 */
    u8 pad7bc[0x4];
    f32 minHomeDistance; /* 0x7c0 */
    u8 pad7c4[0x4];
    s32 kind; /* 0x7c8 */
    f32 playerDistance; /* 0x7cc */
    f32 homeDistance; /* 0x7d0 */
    u8 pad7d4[0x10];
    u8 returning; /* 0x7e4 */
    u8 pad7e5[0x7];
    f32 attackDelay; /* 0x7ec */
    u8 pad7f0[0xc];
    f32 fuse; /* 0x7fc */
    u8 pad800[0x9];
    u8 armed; /* 0x809 */
    u8 pad80a[0xc];
    u8 fuseLit; /* 0x816 */
    u8 pad817[0x5];
    f32 closeRange; /* 0x81c */
    u8 pad820[0x4];
    f32 lookAhead; /* 0x824 */
    u8 pad828[0x18];
    ps2_u128 home; /* 0x840 */
    u8 pad850[0xa0];
    u8 leashed; /* 0x8f0 */
} Gremlin_186510;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x2dc];
    s32 mount;         /* 0x32c */
    u8 pad330[0x108];
    s32 vehicle;       /* 0x438 */
} Player_186510;

extern s32 av1_fn_00158440(s32 self);
extern s32 av1_fn_001847c0(s32 self);
extern void av1_fn_001847e8(s32 self, s32 state);
extern s32 av1_fn_00186128(s32 self);
extern s32 av1_fn_00186498(s32 self);
extern ps2_u128 av1_fn_00186e50(s32 self, f32 seconds);
extern s32 av1_fn_00187cc8(s32 self);
extern s32 av1_fn_00187d68(s32 self, s32 player);
extern void av1_fn_00189e88(s32 self);
extern void av1_fn_0018a2d0(s32 self);
extern s32 av1_fn_001c1950(ps2_u128 position);
extern s32 av1_fn_001e1768(s32 vehicle);
extern s32 av1_fn_00320b28(s32 route, const ps2_u128 *direction);

static __inline__ ps2_u128 minus_186510(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ void set_y_186510(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }

static __inline__ f32 dot_186510(ps2_u128 a, ps2_u128 b) {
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

/* Still near its post, or about to move back towards it. */
#define NEAR_POST_186510(step, homeward) \
    (self->homeDistance < self->minHomeDistance || dot_186510(step, homeward) > 0.0f)

static __inline__ s32 can_attack_186510(const Gremlin_186510 *self) {
    s32 can;
    if (self->armed) can = 1;
    else can = 0;
    if (self->kind == 3) can = 1;
    return can;
}

/* Free to chase: near its post, heading back to it, or with the player right beside it. */
static __inline__ s32 may_go_186510(const Gremlin_186510 *self, ps2_u128 step, ps2_u128 homeward) {
    return NEAR_POST_186510(step, homeward) || self->playerDistance < self->closeRange;
}

/* One thinking step of a gremlin; true when it should carry on with what it was doing. */
s32 func_00186510(s32 object) {
    Gremlin_186510 *self = (Gremlin_186510 *)PS2_PTR(object);
    s32 state = av1_fn_001847c0(object);
    s32 playerObject = av1_fn_001c1950(self->position);
    const Player_186510 *player = (const Player_186510 *)PS2_PTR(playerObject);

    if (self->leashed && !av1_fn_00158440(object)) {
        av1_fn_00189e88(object);
        return 0;
    }
    if (self->kind == 1 && (self->playerDistance < 0.75f || (self->fuseLit && self->fuse <= 0.0f))) {
        av1_fn_0018a2d0(object);
        return 0;
    }
    if (state != 1 && !av1_fn_00187cc8(object)) {
        s32 chase = 1;
        if (can_attack_186510(self) && self->playerDistance < self->attackRange && self->attackDelay <= 0.0f) {
            if (!av1_fn_00186128(object)) return 0;
        }
        if (player->mount == 3 && av1_fn_001e1768(player->vehicle) != 5) chase = 0;
        if (self->chaseRange <= self->attackRange && self->armed) chase = 0;
        if (chase && self->playerDistance < self->chaseRange) {
            ps2_u128 step = minus_186510(av1_fn_00186e50(object, self->lookAhead), self->position);
            ps2_u128 homeward = minus_186510(self->home, self->position);
            u8 go;
            set_y_186510(&homeward, 0.0f);
            go = may_go_186510(self, step, homeward);
            if (go) {
                ps2_u128 direction = minus_186510(player->position, self->position);
                s32 blocked = av1_fn_00320b28(self->route, &direction);
                if (self->kind == 2 || !blocked) {
                    av1_fn_001847e8(object, 1);
                    return 0;
                }
            }
        }
    }
    if (state != 8 && !self->returning && self->playerDistance < self->homeRange && !(state == 1 || state == 2)) {
        ps2_u128 step = minus_186510(av1_fn_00186e50(object, self->lookAhead), self->position);
        ps2_u128 homeward = minus_186510(self->home, self->position);
        set_y_186510(&homeward, 0.0f);
        if (NEAR_POST_186510(step, homeward)) {
            if (!av1_fn_00186498(object)) return 0;
        }
    }
    return av1_fn_00187d68(object, playerObject) != 0;
}
