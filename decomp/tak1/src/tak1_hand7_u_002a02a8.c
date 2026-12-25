#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002a0830(void);
extern s32 av1_fn_002a08b0(void);
extern void av1_fn_0021f390(s32 list, s32 node);
extern void av1_fn_00257e10(s32 desc);
extern u8 av1_g_0044131c[];

typedef struct { f32 x, y, z; } Vec3_2a02a8;
typedef struct {
    s32 flags;
    Vec3_2a02a8 dir;
    s32 pad10[2];
    Vec3_2a02a8 color;
    s32 pad24[7];
} LightDesc_2a02a8;
#define LIGHT_2a02a8(light) ((LightDesc_2a02a8 *)PS2_PTR((light) + 0x10))
typedef struct { ps2_u128 q[4]; } Quad4_2a02a8;


static __inline__ void vec3_set_2a02a8(Vec3_2a02a8 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static __inline__ f32 vec3_len_2a02a8(const Vec3_2a02a8 *v) {
    Vec3_2a02a8 sq;
    f32 len;
    vec3_set_2a02a8(&sq, v->x * v->x, v->y * v->y, v->z * v->z);
    PS2_FPU_SQRT_S(len, sq.x + sq.y + sq.z);
    return len;
}

/* v /= k, returning the new value like a C++ operator does. */
static __inline__ Vec3_2a02a8 vec3_div_2a02a8(Vec3_2a02a8 *v, f32 k) {
    Vec3_2a02a8 r;
    f32 inv = 1.0f / k;
    vec3_set_2a02a8(&r, v->x * inv, v->y * inv, v->z * inv);
    *v = r;
    return *v;
}

/* Allocates a light, copies the descriptor into it, normalizes a directional one and doubles its colour. */
s32 func_002A02A8(s32 desc) {
    s32 light = av1_fn_002a0830();

    if (light == 0) return 0;
    av1_fn_0021f390(PS2_ADDR(av1_g_0044131c), light);
    *(Quad4_2a02a8 *)PS2_PTR(light + 0x10) = *(Quad4_2a02a8 *)PS2_PTR(desc);
    if (LIGHT_2a02a8(light)->flags & 4) {
        f32 len = vec3_len_2a02a8(&LIGHT_2a02a8(light)->dir);
        vec3_div_2a02a8(&LIGHT_2a02a8(light)->dir, len);
    }
    LIGHT_2a02a8(light)->color.x *= 2.0f;
    LIGHT_2a02a8(light)->color.y *= 2.0f;
    LIGHT_2a02a8(light)->color.z *= 2.0f;
    av1_fn_00257e10(light + 0x10);
    av1_fn_002a08b0();
    return *(s32 *)PS2_PTR(light + 0x50);
}
