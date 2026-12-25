#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0029d6a8(s32 id);
extern void av1_fn_0029e7e0(void *wave);
extern s32 av1_g_00441300[];

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad_00[0x18];
    Vec3 position;          /* 0x18 */
    f32 start;              /* 0x24 */
    f32 length;             /* 0x28 */
    f32 speed;              /* 0x2c */
    f32 middle;             /* 0x30 */
    f32 swing;              /* 0x34 */
    f32 scale;              /* 0x38 */
    f32 fade;               /* 0x3c */
    f32 phase;              /* 0x40 */
    u8 flags;               /* 0x44 */
} Wave;

typedef struct {
    u8 pad_00;
    u8 kind;
    u16 flags;
    s32 handle;
    u8 pad_08[4];
    Wave wave;              /* 0x0c */
} Emitter;

#define EMITTER_FLAGS 0x31
#define WAVE_SWINGS 1
#define WAVE_FADES 2
#define WAVE_KEEPS 4

static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ void set_vec(Vec3 *v, ps2_u128 q) {
    PS2_MMI_SW_W0(&v->x, q);
    v->y = lane_y(q);
    v->z = lane_z(q);
}

static __inline__ Vec3 vec_from_quad(ps2_u128 q) {
    Vec3 v;
    set_vec(&v, q);
    return v;
}

/* Creates an emitter whose strength swings between `low` and `high`. Returns its handle, or 0 when none is free. */
s32 func_0029E048(const ps2_u128 *position, u16 flags, u8 wave_flags, u16 id, f32 start, f32 length, f32 speed, f32 low,
    f32 high, f32 fade, f32 phase) {
    Emitter *emitter = av1_fn_0029d6a8(id);

    if (emitter == 0) return 0;
    emitter->kind = 1;
    emitter->flags = flags | (emitter->flags | EMITTER_FLAGS);
    emitter->wave.position = vec_from_quad(*position);
    emitter->wave.start = start;
    emitter->wave.length = length;
    emitter->wave.speed = speed;
    emitter->wave.middle = (low + high) * 0.5f;
    emitter->wave.swing = (high - low) * 0.5f;
    emitter->wave.scale = 1.0f;
    emitter->wave.fade = fade;
    emitter->wave.phase = phase;
    emitter->wave.flags = wave_flags;
    if (speed != 0.0f && low < high) emitter->wave.flags |= WAVE_SWINGS;
    if (fade != 0.0f && !(emitter->wave.flags & WAVE_KEEPS)) emitter->wave.flags |= WAVE_FADES;
    av1_g_00441300[0] = PS2_ADDR(&emitter->wave);
    av1_fn_0029e7e0(&emitter->wave);
    return emitter->handle;
}
