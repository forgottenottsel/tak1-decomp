#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x14c];
    f32 driftX; /* 0x14c */
    f32 driftZ; /* 0x150 */
} Emitter_281a78;

typedef struct {
    u8 pad00[0x40];
    u32 colour;         /* 0x40 */
    u8 pad44[4];
    f32 timeLeft;       /* 0x48 */
    s32 emitter; /* 0x4c */
    ps2_u128 position;  /* 0x50 */
    u8 pad60[0x10];
    f32 angle;          /* 0x70 */
    f32 spin;           /* 0x74 */
    f32 growUntil;      /* 0x78 */
    f32 shrinkFrom;     /* 0x7c */
    f32 scale;          /* 0x80 */
    f32 growth;         /* 0x84 */
    f32 shrinkage;      /* 0x88 */
    f32 fadeInUntil;    /* 0x8c */
    f32 fadeOutFrom;    /* 0x90 */
    f32 alpha;          /* 0x94 */
    f32 fadeIn;         /* 0x98 */
    f32 fadeOut;        /* 0x9c */
} Particle_281a78;

extern u32 av1_fn_002126d0(f32 value);
extern void av1_fn_00281300(s32 particle);

/* The smaller of two numbers. */
static __inline__ u32 min_281a78(u32 a, u32 b) {
    return a < b ? a : b;
}

/* 1 when x is close enough to zero to ignore. */
static __inline__ s32 is_zero_281a78(f32 x) {
    f32 size;
    PS2_FPU_ABS_S(size, x);
    return size < 1.0e-07f;
}

/* v moved by dx along x and dz along z. */
static __inline__ ps2_u128 move_xz_281a78(ps2_u128 v, f32 dx, f32 dz) {
    ps2_u128 y, x, z, r;
    ps2_u128 stepX, stepZ;
    f32 newX, newZ;
    PS2_VU0J_QMTC2(stepZ, dz);
    PS2_VU0J_QMTC2(stepX, dx);
    PS2_VU0J_VBC(add, z, x, z, stepZ, v);
    PS2_VU0J_VBC(add, x, x, x, v, stepX);
    PS2_MMI_PROT3W_NV(y, v);
    PS2_VU0J_QMFC2(newX, x);
    PS2_VU0J_QMFC2(newZ, z);
    PS2_MMI_PEXTLW_NV(r, newZ, newX);
    PS2_MMI_PEXTLW_NV(r, y, r);
    return r;
}

/* Advances one particle: spin, drift, size and fade; its quad is rebuilt if spin or size changed. */
void func_00281A78(Particle_281a78 *self, f32 seconds) {
    s32 changed = 0;
    u32 alpha;
    u8 still = is_zero_281a78(self->spin);

    if (!still) {
        self->angle += self->spin * seconds;
        changed = 1;
    }
    self->position = move_xz_281a78(self->position, seconds * ((Emitter_281a78 *)PS2_PTR(self->emitter))->driftX, seconds * ((Emitter_281a78 *)PS2_PTR(self->emitter))->driftZ);
    if (self->timeLeft > self->growUntil) {
        self->scale += self->growth * seconds;
        changed = 1;
    } else if (self->timeLeft < self->shrinkFrom) {
        self->scale += self->shrinkage * seconds;
        changed = 1;
    }
    if (self->timeLeft > self->fadeInUntil) {
        self->alpha += self->fadeIn * seconds;
    } else if (self->timeLeft < self->fadeOutFrom) {
        self->alpha += self->fadeOut * seconds;
    }
    alpha = av1_fn_002126d0(self->alpha * 255.0f);
    self->colour = min_281a78(alpha, 0xff) << 24 | 0xffffff;
    if (changed) av1_fn_00281300(PS2_ADDR(self));
}
