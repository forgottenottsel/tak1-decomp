#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s8 used;
    u8 pad_01[0xf];
    ps2_u128 pos;   /* 0x10 */
    s32 serial;     /* 0x20 */
    u8 pad_24[0xc];
} Crumb;

typedef struct {
    u8 pad_000[0x1c0];
    s32 next;       /* 0x1c0: slot to write, -1 before the first */
    s32 serial;     /* 0x1c4 */
} Walker;

extern u8 av1_g_00433e20[]; /* Crumb[40] */
#define CRUMBS ((Crumb *)(void *)av1_g_00433e20)

static __inline__ f32 dist2(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 one, d;
    f32 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(r, one);
    return r;
}

static __inline__ void vec_set(ps2_u128 *dst, const ps2_u128 *src) {
    *dst = *src;
}

/* Drops a crumb at a position, unless the last one is less than a quarter unit away. */
void func_001A9FA8(Walker *self, const ps2_u128 *pos) {
    if (self->next == -1) {
        vec_set(&CRUMBS[0].pos, pos);
        CRUMBS[0].used = 1;
        CRUMBS[0].serial = self->serial;
        self->next = 1;
        self->serial++;
    } else {
        s32 last = self->next - 1;
        if (last < 0) {
            last = 39;
        }
        if (dist2(pos, &CRUMBS[last].pos) >= 0.0625f) {
            vec_set(&CRUMBS[self->next].pos, pos);
            CRUMBS[self->next].used = 1;
            CRUMBS[self->next].serial = self->serial;
            self->serial++;
            self->next = (self->next + 1) % 40;
        }
    }
}
