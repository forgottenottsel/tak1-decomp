#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { s32 pad0; s32 vtable; } Sensor;
typedef struct { s32 pad0; f32 falling; f32 rising; } MoveSettings;
typedef struct {
    u8 pad0[0x40]; ps2_u128 position;
    u8 pad50[0x1c]; f32 velocity_y;
    u8 pad70[0x27c]; s32 settings;
    u8 pad2f0[0x108]; s32 ground_height; s32 water_height; s32 in_water; s32 water_level;
} Body;
typedef struct { f32 enter; f32 stay; } SwimDepth;
typedef struct { s32 body; s32 pad4; s32 depth; u8 padc[0x524]; u8 swimming; } Swimmer;
typedef struct { s32 pad0; s32 id; } Level;
typedef struct { u8 pad0[0x21c]; s32 level; } Game;

#define BODY(self) ((Body *)PS2_PTR((self)->body))
#define ENTRY(sensor, off) ((const VEntry *)PS2_PTR((sensor)->vtable + (off)))
/* Reads a sensor's current value into `out`. */
#define SENSOR_READ(sensor, out) \
    PS2_CALLFN(void, (s32, void *), ENTRY((Sensor *)PS2_PTR(sensor), 0x10)->fn) \
        ((sensor) + ENTRY((Sensor *)PS2_PTR(sensor), 0x10)->delta, out)

extern "C" {
extern s32 av1_gp_00421f38; /* the game */
}

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* The dry pocket of level 7, where the water sensors are wrong. */
static __inline__ bool in_dry_pocket(ps2_u128 p) {
    return lane_x(p) > -40.0f && lane_z(p) < -230.0f && lane_y(p) < 12.0f && lane_y(p) > -2.5f;
}
static __inline__ f32 add_y(f32 a, const ps2_u128 *v) {
    ps2_u128 q;
    f32 r;
    PS2_VU0J_QMTC2(q, a);
    PS2_VU0J_VBC(add, y, x, q, q, *v);
    PS2_MMI_W0_F(r, q);
    return r;
}
static __inline__ f32 next_height(const Body *body) {
    f32 v = body->velocity_y;

    if (v > 0.0f) v *= ((const MoveSettings *)PS2_PTR(body->settings))->rising;
    else v *= ((const MoveSettings *)PS2_PTR(body->settings))->falling;
    return v;
}
static __inline__ bool is_above(f32 height, f32 level) { return level < height; }

/* 1 when the body should swim: under the water surface and deep enough, with a smaller depth needed to keep swimming. */
extern "C" s32 func_002015E8(Swimmer *self) {
    struct { u8 in_water; f32 surface; f32 ground; f32 water; } now;
    f32 water;

    SENSOR_READ(BODY(self)->in_water, &now.in_water);
    if (now.in_water) {
        if (((Level *)PS2_PTR(((Game *)PS2_PTR(av1_gp_00421f38))->level))->id == 7 && in_dry_pocket(BODY(self)->position)) return 0;
        SENSOR_READ(BODY(self)->water_level, &now.surface);
        if (is_above(add_y(next_height(BODY(self)), &BODY(self)->position), now.surface)) return 0;
        SENSOR_READ(BODY(self)->ground_height, &now.ground);
        if (now.surface - now.ground < (self->swimming ? ((SwimDepth *)PS2_PTR(self->depth))->stay : ((SwimDepth *)PS2_PTR(self->depth))->enter)) return 0;
        SENSOR_READ(BODY(self)->water_height, &now.water);
        if (now.water > now.surface) return 1;
    } else {
        SENSOR_READ(BODY(self)->water_height, &water);
        if (water >= 100000.0f) return 0;
    }
    return self->swimming;
}
