#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0xa]; s16 type; } SurfaceInfo;
typedef struct { u8 pad0[0xf0]; s32 info; } Surface;
typedef struct { u8 value; } Flag; /* a yes or no */
typedef struct { u32 count; u32 flags; s32 unused; } Slot;
typedef struct { u8 pad0[0x18]; Slot slots[64]; s32 current; s32 unused; s32 power_item; } Bag;
typedef struct {
    u8 pad0[0x40]; ps2_u128 position; u8 pad50[0x30]; ps2_u128 velocity; u8 pad90[0x14]; s32 surface; u8 pada8[0x14]; s32 effect;
    u8 padc0[0x1d4]; s32 state; u8 pad298[0xec]; f32 heading; u8 pad388[0x3ac0]; s32 bag; u8 pad3e4c[4]; u8 weapons[0x257]; u8 armed;
    u8 pad40a8[0x440]; f32 miss_level;
} Body;
typedef struct {
    s32 body; u8 pad4[0xfe8]; u8 on_ground; u8 padfed[0x15b]; u8 thrown; u8 thrown_forward; u8 pad114a[0x16]; s32 last_hurt;
} Mover;
typedef struct { s32 unused; s32 number; } Level;
typedef struct { u8 pad0[0x21c]; s32 level; } Session;

extern s32 av1_fn_001f19c0(void *self);
extern s32 av1_fn_00136bf0(void);
extern u8 av1_fn_001b9440(s32 body);
extern void av1_fn_001bea38(s32 body, f32 amount);
extern void av1_fn_001c19a0(s32 body, u16 animation, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_001c2260(s32 body);
extern void av1_fn_001c24c0(s32 body);
extern void av1_fn_001c7368(void *weapons);
extern void av1_fn_001e5fb0(void *self);
extern void av1_fn_001e62a8(void *self);
extern void av1_fn_00288230(const char *sound, ps2_u128 position, s32 a2);
extern void av1_fn_002c3b48(void *music, s32 sound, s32 a2, s32 a3);
extern void av1_fn_002db908(s32 effect);
extern void av1_fn_002dba30(s32 effect, f32 amount);
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */
extern s32 av1_g_0043f9a0[]; /* time */
extern u8 av1_g_004442a8[];
extern const char av1_g_00426c60[];
extern f32 av1_gp_0042b840; /* pi */
extern f32 av1_gp_0042b844; /* 2 pi */
extern f32 av1_gp_0042b848; /* pi / 2 */

#define BODY(self) ((Body *)PS2_PTR((self)->body))
#define BAG(self) ((const Bag *)PS2_PTR(BODY(self)->bag))
#define SURFACE_TYPE(body) (((const SurfaceInfo *)PS2_PTR(((const Surface *)PS2_PTR((body)->surface))->info))->type)
#define LEVEL(session) ((const Level *)PS2_PTR(((const Session *)PS2_PTR(session))->level))
#define ITEM_1B 0x1b
#define ITEM_1D 0x1d

static __inline__ s32 absolute(s32 value) { s32 r; PS2_MMI_PABSW_S32(r, value); return r; }
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }
static __inline__ ps2_u128 negated(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) { ps2_u128 k; PS2_VU0J_QMTC2(k, s); PS2_VU0J_VBC(mul, x, xyzw, k, v, k); return k; }
static __inline__ ps2_u128 sum(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_gp_0042b840) a += av1_gp_0042b844;
    while (a > av1_gp_0042b840) a -= av1_gp_0042b844;
    return a;
}
static __inline__ f32 magnitude(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ u8 nearly_equal(f32 a, f32 b) { return magnitude(a - b) < 1e-7f; }
static __inline__ s32 is_busy(const Body *body) { return !(body->state < 3); }
static __inline__ u8 is_current(const Bag *bag, s32 item) { return bag->current == item; }
static __inline__ u8 is_power(const Bag *bag, s32 item) { return bag->power_item == item; }
/* The item is in use, or there is one in the bag. */
static __inline__ Flag has_item(const Bag *bag, s32 item) {
    Flag has;

    has.value = is_current(bag, item) || is_power(bag, item) || bag->slots[item].count != 0;
    return has;
}

/* Hits a character with something of the given kind: takes `damage`, and pushes it against `direction` with `force`,
 * hard enough hits throwing it into the air. */
void func_001ECF08(Mover *self, s32 unused, ps2_u128 direction, s32 kind, f32 force, f32 damage) {
    (void)unused;
    if (av1_fn_001f19c0(self) == 3) return;
    if (is_busy(BODY(self)) || SURFACE_TYPE(BODY(self)) == 0x3e00) return;
    if (kind == 0x28 || kind == 0x3d) {
        if (absolute(av1_g_0043f9a0[0] - self->last_hurt) > 10) {
            self->last_hurt = av1_g_0043f9a0[0];
            av1_fn_001bea38(self->body, -damage);
        }
    } else {
        switch (LEVEL(av1_fn_00136bf0())->number) {
        case 9:
        case 10:
            if (av1_fn_001b9440(self->body) != 1) return;
            av1_fn_001bea38(self->body, -damage);
            break;
        default:
            av1_fn_001bea38(self->body, -damage);
        }
    }
    if (kind == 0xf) {
        av1_fn_002c3b48(av1_g_004442a8, 0xa00ea, 0, 0);
        av1_fn_002dba30(BODY(self)->effect, 1.0f);
        av1_fn_002db908(BODY(self)->effect);
        av1_fn_00288230(av1_g_00426c60, BODY(self)->position, 0);
        if (nearly_equal(BODY(self)->miss_level, 1.0f)) {
            BODY(self)->miss_level = 1.5f;
        } else if (nearly_equal(BODY(self)->miss_level, 1.5f)) {
            BODY(self)->miss_level = 2.0f;
        } else if (nearly_equal(BODY(self)->miss_level, 2.0f)) {
            BODY(self)->miss_level = 3.0f;
            av1_fn_001bea38(self->body, -500.0f);
        }
    } else {
        ps2_u128 push = negated(direction);
        ps2_u128 away = scaled(push, force);
        Flag backward;

        push = away;
        if (self->on_ground) {
            switch (kind) {
            case 0x13:
            case 0x14:
                set_y(&push, 0.0f);
                break;
            default:
                set_y(&push, larger(lane_y(away), force * 0.3f));
            }
        }
        backward.value = 0;
        if (force > 5.0f) {
            f32 heading;

            BODY(self)->velocity = sum(BODY(self)->velocity, push);
            heading = av1_fn_0037cdc8(lane_x(push), lane_z(push));
            if (__builtin_fabsf(wrap_angle(BODY(self)->heading - heading)) > av1_gp_0042b848) {
                heading = wrap_angle(heading + av1_gp_0042b840);
                backward.value = 1;
            }
            BODY(self)->heading = heading;
        }
        av1_fn_001c24c0(self->body);
        if (force > 5.0f) {
            if (av1_fn_001f19c0(self) != 6) {
                av1_fn_001e62a8(self);
                self->thrown = 1;
                self->thrown_forward = !backward.value;
            }
        } else {
            if (av1_fn_001f19c0(self) == 6) av1_fn_001e5fb0(self);
            av1_fn_001c19a0(self->body, 0x1400, 0, 0, 0, 1);
        }
        if (has_item(BAG(self), ITEM_1B).value || has_item(BAG(self), ITEM_1D).value) {
            if (has_item(BAG(self), ITEM_1B).value) av1_fn_001c2260(self->body);
            BODY(self)->armed = 0;
            av1_fn_001c7368(BODY(self)->weapons);
        }
    }
}
