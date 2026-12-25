#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0027ea70(u8 *a0, f32 f12);
extern void av1_fn_0027ec38(u8 *a0, f32 f12);
extern void av1_fn_0027f130(u8 *a0, f32 f12);
extern void av1_fn_0027f7a8(u8 *a0);
extern void av1_fn_00281c08(void *a0, f32 f12, void *a1);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 data;
    s32 count;
} Vec;

static inline void **vec_at(Vec *v, s32 idx) {
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return 0;
    }
    return &((void **)PS2_PTR(v->data))[idx];
}

void func_0027C238(u8 *a0, void *a1, f32 dt) {
    u32 count;
    u32 i;
    f32 *src;
    f32 *dst;
    Vec3 *bc;
    f32 *cur = (f32 *)(a0 + 0x138);
    f32 *target = (f32 *)(a0 + 0x13c);

    count = (u32)(*(Vec **)a0)->count;
    *(f32 *)(a0 + 0x158) = dt;
    *(f32 *)(a0 + 0x154) += dt;

    if (*cur != *target) {
        if (*cur > *target) {
            *cur -= *(f32 *)(a0 + 0x140) * dt;
            if (*cur < *target) {
                *cur = *target;
            }
        } else {
            *cur += *(f32 *)(a0 + 0x140) * dt;
            if (*cur > *target) {
                *cur = *target;
            }
        }
    }

    *(Vec3 *)(a0 + 0x74) = *(Vec3 *)(a0 + 0x1c);
    *(Vec3 *)(a0 + 0x80) = *(Vec3 *)(a0 + 0x28);
    *(f32 *)(a0 + 0x8c) = *(f32 *)(a0 + 0x34);

    src = (f32 *)(a0 + 0x40);
    dst = (f32 *)(a0 + 0x98);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];

    bc = (Vec3 *)(a0 + 0xbc);
    *bc = *(Vec3 *)(a0 + 0x64);
    bc->y += *(f32 *)(a0 + 0x138);

    av1_fn_0027ea70(a0, dt);
    av1_fn_0027ec38(a0, dt);
    av1_fn_0027f7a8(a0);
    av1_fn_0027f130(a0, dt);

    for (i = 0; i < count; i++) {
        av1_fn_00281c08(*vec_at(*(Vec **)a0, (s32)i), dt, a1);
    }
}
