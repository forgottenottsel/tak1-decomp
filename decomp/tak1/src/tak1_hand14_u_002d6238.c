#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002d27d8(void *path);
extern void av1_fn_002855b0(ps2_u128 from, ps2_u128 to, s32 colour);
extern f32 av1_fn_002d27d0(void *path);
extern void av1_fn_002855e8(ps2_u128 at, s32 colour, f32 size);

typedef struct {
    s16 delta;
    s16 pad;
    s32 code;
} Virtual;

typedef struct {
    u8 pad_00[0x10];
    Virtual position_at;  /* 0x10 */
} PathTable;

typedef struct {
    ps2_u128 near_from;  /* 0x00 */
    ps2_u128 near_to;    /* 0x10 */
} Handles;

typedef struct {
    u8 pad_00[0x14];
    s32 vtable;      /* 0x14: PathTable */
    s32 count;       /* 0x18 */
    s32 points;      /* 0x1c: ps2_u128[] */
    u8 pad_20[0x44];
    s32 handles;     /* 0x64: Handles[], one for each segment */
} Path;

#define HANDLES(path) ((const Handles *)PS2_PTR((path)->handles))
#define POINTS(path) ((const ps2_u128 *)PS2_PTR((path)->points))

static __inline__ s32 path_count(const Path *path) {
    return path->count;
}

static __inline__ ps2_u128 position_at(Path *path, f32 time) {
    const PathTable *table = (const PathTable *)PS2_PTR(path->vtable);
    return PS2_CALLFN(ps2_u128, (void *, f32), table->position_at.code)((u8 *)path + table->position_at.delta, time);
}

static __inline__ s32 float_bits(f32 x) {
    s32 bits;
    PS2_FPU_MFC1(bits, x);
    return bits;
}

/* The position at the end of the path. */
static __inline__ ps2_u128 end_position(Path *path) {
    const Virtual *slot = &((const PathTable *)PS2_PTR(path->vtable))->position_at;
    return PS2_CALLFN(ps2_u128, (void *, f32), slot->code)((u8 *)path + slot->delta, av1_fn_002d27d0(path));
}

/* The smallest whole number that is not below x. */
static __inline__ s32 round_up(f32 x) {
    const f32 no_fraction = 12582912.0f;   /* 1.5 * 2^23: adding and subtracting it drops the fraction */
    f32 whole = x + no_fraction - no_fraction;
    s32 rest = float_bits(x - whole) > 0;
    return (s32)(whole + (f32)rest);
}

/* Draws a curved path: a marker for every point and handle, and lines between the positions at every time step. */
void func_002D6238(Path *self, f32 step) {
    s32 i;
    s32 step_count;
    s32 k;
    for (i = 0; i < path_count(self); i++) {
        ps2_u128 from = POINTS(self)[i];
        ps2_u128 to;
        ps2_u128 near_from;
        ps2_u128 near_to;
        if (i == path_count(self) - 1) {
            to = av1_fn_002d27d8(self) ? POINTS(self)[0] : from;
        } else {
            to = POINTS(self)[i + 1];
        }
        av1_fn_002855e8(from, 3, 0.025f);
        if (i == 0) {
            av1_fn_002855e8(from, 1, 0.025f);
        }
        if (i == path_count(self) - 1) {
            av1_fn_002855e8(to, 0, 0.025f);
        }
        near_from = HANDLES(self)[i].near_from;
        near_to = HANDLES(self)[i].near_to;
        av1_fn_002855e8(near_from, 2, 0.025f);
        av1_fn_002855e8(near_to, 2, 0.025f);
    }
    step_count = round_up(av1_fn_002d27d0(self) / step);
    for (k = 0; k < step_count; k++) {
        ps2_u128 from = position_at(self, (f32)k * step);
        f32 time = (f32)(k + 1) * step;
        ps2_u128 to = position_at(self, time);
        if (time > av1_fn_002d27d0(self)) {
            if (av1_fn_002d27d8(self)) {
                to = position_at(self, 0.0f);
            } else {
                to = end_position(self);
            }
        }
        av1_fn_002855b0(from, to, 5);
    }
}
