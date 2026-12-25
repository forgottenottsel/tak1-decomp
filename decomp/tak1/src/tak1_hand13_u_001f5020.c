#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x104]; s32 flags; } Body;
typedef struct {
    s32 kind; u8 pad4[0x3c]; ps2_u128 position; u8 pad50[0x54]; s32 body;
    u8 pada8[0x1c0]; s32 state; u8 pad26c[0x54]; ps2_u128 rotation;
} Prop;
typedef struct {
    u8 pad0[0x40]; ps2_u128 position; u8 pad50[0x334]; f32 heading;
    u8 pad388[0x3f8c]; s32 nearby; s32 nearby_count; u8 pad431c[0xc]; s32 target;
} Actor;
typedef struct { u8 pad0[4]; s32 kind; } Mode;
typedef struct { u8 pad0[0x21c]; s32 mode; } Game;

#define LEVEL_REACH_SQUARED 1.3225f

extern void av1_fn_001a91e8(const void *from, f32 x, f32 z, void *angle);
extern s32 av1_fn_002be600(s32 body, s32 slot, s32 animation);
extern s32 av1_fn_002be650(s32 body, s32 slot, const char *name);
extern s32 av1_g_00421f38;
extern const char av1_g_00426dc8[];
extern const s32 av1_g_0042c850[2];
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern f32 av1_g_0042b860;
extern f32 av1_g_0042b864;

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ f32 absolute(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}
/* x*x + z*z */
static __inline__ f32 level_length_squared(ps2_u128 v) {
    ps2_u128 d;
    f32 r;
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    PS2_VU0J_QMFC2(r, d);
    return r;
}
static __inline__ u8 within_reach(ps2_u128 delta) { if (absolute(lane_y(delta)) < 0.25f && level_length_squared(delta) < LEVEL_REACH_SQUARED) return 1; return 0; }
/* A type is a pair: value, then the mask to compare it under. */
static __inline__ const s32 *wanted_type(void) { return av1_g_0042c850; }
static __inline__ s32 is_kind(const Prop *prop, const s32 *type) { return (prop->kind & type[1]) == type[0]; }

static __inline__ Prop *nearby(const Actor *self, s32 i) {
    const s32 *entry = (const s32 *)PS2_PTR(self->nearby) + i;
    return (Prop *)PS2_PTR(*entry);
}

static __inline__ const ps2_u128 *position_of(const Prop *prop) { return &prop->position; }
/* Looks for a prop within arm's reach that the actor faces squarely, and makes it the target. */
s32 func_001F5020(Actor *self) {
    s32 count = self->nearby_count;
    s32 i;

    for (i = 0; i < count; i++) {
        Prop *prop = nearby(self, i);

        if (is_kind(prop, wanted_type()) && prop->state == 6 && (((const Body *)PS2_PTR(prop->body))->flags & 0x1200) == 0) {
            ps2_u128 from = self->position;
            ps2_u128 to = *position_of(prop);
            f32 heading = wrap_angle(self->heading);
            f32 facing = wrap_angle(lane_y(prop->rotation));

            if (within_reach(vec_sub(from, to))) {
                f32 angle;

                av1_fn_001a91e8(&from, lane_x(to), lane_z(to), &angle);
                angle = wrap_angle(angle * av1_g_0042b860 - heading) * av1_g_0042b864;
                if (absolute(angle) < 90.0f && absolute(heading - facing) < 90.0f * av1_g_0042b860) {
                    if (((const Mode *)PS2_PTR(((const Game *)PS2_PTR(av1_g_00421f38))->mode))->kind == 5
                        && av1_fn_002be600(prop->body, 3, av1_fn_002be650(prop->body, 3, av1_g_00426dc8)) == 1) return 0;
                    self->target = PS2_ADDR(prop);
                    return 1;
                }
            }
        }
    }
    return 0;
}
