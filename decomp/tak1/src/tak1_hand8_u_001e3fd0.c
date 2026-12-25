#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[]; /* frame time */
extern s32 av1_gp_00421628;
extern s32 av1_gp_00421f38;
extern const char av1_g_00425aa8[]; /* "buzzer" */
extern const char av1_g_00425ab0[]; /* "GENP010" */
extern u32 av1_fn_0020df38(s32 shape, s32 item);
extern s32 av1_fn_00287fe0(const char *name, s32 a1, f32 volume, f32 delay);
extern void av1_fn_00124080(s32 self, s32 a1, s32 a2, f32 time);
extern void av1_fn_0013dd08(s32 self, const char *name, s32 a2);
extern void av1_fn_001c4750(s32 shape, s32 item, s32 a2, s32 count);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

typedef struct {
    s32 player;
    u8 pad4[0x194];
    u8 active; /* 0x198 */
    u8 pad199[3];
    f32 timer; /* 0x19c */
} ShapeCharge;

/* One 12-byte record per shape; cost is how many pickups a change uses. */
typedef struct {
    s32 pad[2];
    u32 cost;
} ShapeInfo;

#define SHAPE(self) S32AT((self)->player, 0x3e48)

static __inline__ u32 shape_cost(s32 shape) {
    return ((ShapeInfo *)PS2_PTR(S32AT(shape, 0x314)))[S32AT(shape, 0x334)].cost;
}

static __inline__ s32 can_afford(s32 shape) {
    return av1_fn_0020df38(shape, 6) >= shape_cost(shape);
}

/* Moves a timer towards zero without passing it. */
static __inline__ void step_to_zero(f32 *timer, f32 dt) {
    if (*timer > 0.0f) {
        *timer -= dt;
        if (*timer < 0.0f) {
            *timer = 0.0f;
        }
    } else if (*timer < 0.0f) {
        *timer += dt;
        if (*timer > 0.0f) {
            *timer = 0.0f;
        }
    }
}

/* Drops the shape charge and its flag. */
static __inline__ void stop_charge(ShapeCharge *self) {
    self->active = 0;
    self->timer = 0.0f;
}

/* Charges the player for keeping a shape: pays its cost every second, or sounds the buzzer when it runs out. */
void func_001E3FD0(ShapeCharge *self) {
    f32 dt = av1_g_0043f9bc[0];
    s32 shape = SHAPE(self);

    if (S32AT(shape, 0x334) != 0 && (self->timer > 0.0f || can_afford(shape))) {
        step_to_zero(&self->timer, dt);
        if (self->timer == 0.0f && dt > 0.0f) {
            if (can_afford(SHAPE(self))) {
                av1_fn_001c4750(SHAPE(self), 6, 0, shape_cost(SHAPE(self)));
                self->timer = 1.0f;
            } else {
                stop_charge(self);
                av1_fn_00287fe0(av1_g_00425aa8, 0, 1.0f, 0.0f);
                av1_fn_00124080(av1_gp_00421628 + 0x5114, 0x10, 1, 2.0f);
                av1_fn_0013dd08(av1_gp_00421f38, av1_g_00425ab0, 4);
            }
        }
    } else {
        stop_charge(self);
    }
}
