#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern u8 av1_s9w13s5_g_00441338[];
extern void av1_s9w13s5_fn_002a0990(f32 *v);
extern void av1_s9w13s5_fn_00396cb8(const void *in);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} av1_s9w13s5_vec3_2a;

typedef struct {
    u8 pad[0x30];
    f32 x;
    f32 y;
    f32 z;
} av1_s9w13s5_s48;

void av1_s9w13s5_002a01f0(void *arg0) {
    av1_s9w13s5_vec3_2a tmp;
    u8 *g;
    av1_s9w13s5_s48 *s;
    f32 x, y, z;

    g = OPENTAK_ADDR(av1_s9w13s5_g_00441338);
    *(av1_s9w13s5_vec3_2a *)g = *(av1_s9w13s5_vec3_2a *)arg0;
    s = (av1_s9w13s5_s48 *)(g - 0x30);
    x = s->x;
    y = s->y;
    z = s->z;
    s->x = x + x;
    s->y = y + y;
    s->z = z + z;
    av1_s9w13s5_fn_002a0990((f32 *)g);
    tmp = *(av1_s9w13s5_vec3_2a *)g;
    av1_s9w13s5_fn_00396cb8(&tmp);
}
