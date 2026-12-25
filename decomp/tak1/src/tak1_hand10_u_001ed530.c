#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0xa]; s16 type; } SurfaceInfo;
typedef struct { u8 pad0[0xf0]; s32 info; } Surface;
typedef struct { u8 pad0[0x40]; ps2_u128 position; u8 pad50[0x54]; s32 surface; u8 pada8[0x1ec]; s32 state; u8 pad298[0x3f34]; s32 left_light; s32 right_light; u8 pad41d4[0x164]; u8 voice[4]; } Body;
typedef struct { u8 pad0[0x2c]; s32 safe_zone; u8 pad30[0x38e4]; s32 burn; s32 chill; } Effects;
typedef struct { u8 pad0[0x1c]; f32 step; } Clock;
typedef struct { s32 body; u8 pad4[0xfe8]; u8 active; u8 padfed[7]; s32 wanted; u8 padff8[0x154]; s32 current; f32 timer; } Status;
extern s32 av1_gp_00421f38;
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_00426c70[];
extern f32 av1_g_00426c7c[];
extern s32 av1_fn_0014e660(s32 zone, ps2_u128 position);
extern void av1_fn_001bea38(void *body, f32 amount);
extern s32 av1_fn_001c19a0(void *body, u16 id, s32 a2, s32 a3, s32 t0, s32 filter);
extern void av1_fn_001ed768(void *self);
extern void av1_fn_001ed808(void *self);
extern void av1_fn_0029d018(s32 light, s32 on);
extern s32 av1_fn_002c3028(void *voice, const void *name, s32 a2, f32 volume);

#define BODY(self) ((Body *)PS2_PTR((self)->body))
#define EFFECTS ((const Effects *)PS2_PTR(av1_gp_00421f38))
#define SURFACE_TYPE(body) (((const SurfaceInfo *)PS2_PTR(((const Surface *)PS2_PTR((body)->surface))->info))->type)

static __inline__ s32 is_busy(const Body *body) { return !(body->state < 3); }
static __inline__ u8 is_outside(s32 zone, ps2_u128 position) { return av1_fn_0014e660(zone, position) ^ 1; }
static __inline__ void set_lights(const Status *self, s32 on) {
    if (BODY(self)->left_light != 0) av1_fn_0029d018(BODY(self)->left_light, on);
    if (BODY(self)->right_light != 0) av1_fn_0029d018(BODY(self)->right_light, on);
}

/* Runs the status effect on a character: hurts it at intervals while the effect lasts, and cleans up when it ends. */
void func_001ED530(Status *self) {
    s32 previous = self->current;
    if (self->active) {
        if (self->wanted != previous) {
            self->current = self->wanted;
            self->timer = 0.0f;
        }
        self->timer -= ((const Clock *)(const void *)av1_g_0043f9a0)->step;
        if (self->timer <= 0.0f) {
            if (self->current == EFFECTS->burn) {
                if (!is_busy(BODY(self)) && (EFFECTS->safe_zone == 0 || is_outside(EFFECTS->safe_zone, BODY(self)->position)) && SURFACE_TYPE(BODY(self)) != 0x300 && SURFACE_TYPE(BODY(self)) != 0x200) {
                    av1_fn_001c19a0(BODY(self), 0x2500, 0, 1, 0, 1);
                    av1_fn_001bea38(BODY(self), ((const Clock *)(const void *)av1_g_0043f9a0)->step * -0.33333334f);
                    set_lights(self, 1);
                    av1_fn_002c3028(BODY(self)->voice, av1_g_00426c70, 1, 0.6f);
                }
            } else if (self->current == EFFECTS->chill) {
                if (!is_busy(BODY(self))) {
                    av1_fn_001bea38(BODY(self), ((const Clock *)(const void *)av1_g_0043f9a0)->step * -10.0f);
                    av1_fn_001ed768(self);
                    av1_fn_002c3028(BODY(self)->voice, av1_g_00426c70, 1, 0.6f);
                }
            } else {
                self->timer = av1_g_00426c7c[0];
            }
        }
    } else {
        self->current = -1;
    }
    if (self->current != previous) {
        if (previous == EFFECTS->burn) set_lights(self, 0);
        else if (previous == EFFECTS->chill) av1_fn_001ed808(self);
    }
}
