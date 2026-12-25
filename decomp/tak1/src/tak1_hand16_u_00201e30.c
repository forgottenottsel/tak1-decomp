#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[8]; s16 reset_delta; s16 pad0a; s32 reset; u8 pad10[0x28]; s16 stop_delta; s16 pad3a; s32 stop; } Methods;
typedef struct { s32 pad00; s32 methods; } Controller;
typedef struct { u8 pad000[0x80]; ps2_u128 velocity; u8 pad090[0x38c]; s32 mover; } Body;
typedef struct { s32 body; u8 pad004[0x58]; s32 swimmer; u8 pad060[0x4b0]; s32 state; u8 pad514[0x1c]; u8 is_swimming; } Player;

enum { NO_SURFACE = -1, STILL_SURFACE = -2 };

extern s32 av1_fn_00203130(const void *player, void *position);
extern void av1_fn_002a2f48(const void *name, void *position, f32 a, f32 b, f32 c, f32 d, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 last);
extern s32 av1_fn_00288230(const void *name, ps2_u128 position, s32 flags);
extern void av1_fn_0027b368(s32 water, s32 kind, s32 surface, void *position, s32 velocity);
extern u8 av1_g_00427130[]; /* name of the splash */
extern u8 av1_g_00427160[]; /* name of its sound */
extern s32 av1_g_0042cca4;  /* the water */

#define METHODS(address) ((const Methods *)PS2_PTR(((const Controller *)PS2_PTR(address))->methods))

static __inline__ void stop(s32 controller) {
    PS2_CALLFN(void, (s32), METHODS(controller)->stop)(controller + METHODS(controller)->stop_delta);
}
static __inline__ void reset(s32 controller, s32 *speed) {
    PS2_CALLFN(void, (s32, s32 *), METHODS(controller)->reset)(controller + METHODS(controller)->reset_delta, speed);
}
static __inline__ void stop_moving(const Body *body) {
    s32 speed = 0;
    reset(body->mover, &speed);
}

/* Leaves the swimming state, and shows the splash and plays its sound where the player breaks the water surface. */
void func_00201E30(Player *self) {
    ps2_u128 position;
    s32 surface;
    stop(self->swimmer);
    self->is_swimming = 0;
    stop_moving((const Body *)PS2_PTR(self->body));
    surface = av1_fn_00203130(self, &position);
    if (surface != NO_SURFACE) {
        av1_fn_002a2f48(av1_g_00427130, &position, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0, 0, 0, -1, 0);
        av1_fn_00288230(av1_g_00427160, position, 0);
        if (surface != STILL_SURFACE) av1_fn_0027b368(av1_g_0042cca4, 1, surface, &position, PS2_ADDR(&((Body *)PS2_PTR(self->body))->velocity));
    }
    self->state = 3;
}
