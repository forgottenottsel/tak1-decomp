#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const f32 av1_g_00425a14[]; /* a huge squared distance to start from */
extern void av1_fn_001bad48(void *self, ps2_u128 point, f32 radius);

typedef struct { s32 pad_00[4]; s16 this_offset; s16 pad_12; s32 ground_height; } MapMethods;
typedef struct { s32 pad_00; s32 methods; } Map;
typedef struct {
    u8 pad_0000[0x40];
    ps2_u128 pos;          /* 0x0040 */
    u8 pad_0050[0x3a8];
    s32 map;               /* 0x03f8: Map */
    u8 pad_03fc[0x3de4];
    ps2_u128 points[10];   /* 0x41e0 */
    f32 radii[10];         /* 0x4280 */
    u8 used[10];           /* 0x42a8 */
} Spawner;

static __inline__ f32 distance_squared(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 acc;
    ps2_u128 d;
    f32 result;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY(acc, d);
    PS2_VU0J_MADDZK(d, one, acc, d);
    PS2_VU0J_QMFC2(result, d);
    return result;
}

static __inline__ f32 height_of(ps2_u128 point) {
    f32 result;
    PS2_MMI_PROT3W_W1_NV(result, point);
    return result;
}

/* 1 when the point is higher than `height`. */
static __inline__ s32 is_above(ps2_u128 point, f32 height) {
    return height < height_of(point);
}

static __inline__ f32 height_over(ps2_u128 point, f32 height) {
    ps2_u128 h;
    f32 result;
    PS2_VU0J_QMTC2(h, height);
    PS2_VU0J_VBC(sub, x, y, h, point, h);
    PS2_VU0J_VBC_VF0(add, y, x, h, h);
    PS2_VU0J_QMFC2(result, h);
    return result;
}

static __inline__ ps2_u128 with_height(ps2_u128 point, f32 height) {
    ps2_u128 r = point;
    PS2_VU0J_SETI_K(y, r, height);
    return r;
}

/* Use the nearest point, then again on the ground when it hangs less than 50 units above it. */
s32 func_001BABC0(Spawner *self) {
    f32 ground[4];
    s32 nearest = -1;
    f32 best = av1_g_00425a14[0];
    s32 i;
    for (i = 0; i < 10; i++) {
        if (self->used[i]) {
            f32 distance = distance_squared(self->points[i], self->pos);
            if (distance < best) {
                best = distance;
                nearest = i;
            }
        }
    }
    if (nearest >= 0) {
        const Map *map;
        const MapMethods *methods;
        ps2_u128 point;
        u8 above;
        av1_fn_001bad48(self, *(self->points + nearest), self->radii[nearest]);
        map = (const Map *)PS2_PTR(self->map);
        methods = (const MapMethods *)PS2_PTR(map->methods);
        PS2_CALLFN(void, (s32, f32 *), methods->ground_height)(PS2_ADDR(map) + methods->this_offset, ground);
        above = is_above(*(self->points + nearest), ground[0]);
        if (above && height_over(*(self->points + nearest), ground[0]) < 50.0f) {
            point = with_height(*(self->points + nearest), ground[0]);
            *(self->points + nearest) = point;
            av1_fn_001bad48(self, point, self->radii[nearest]);
        }
        return 1;
    }
    return 0;
}
