#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x40]; ps2_u128 position; u8 pad50[0x380]; ps2_u128 velocity; } Character;
typedef struct { u8 pad0[0xb0]; u8 busy; } Shadow;
typedef struct {
    s32 character; u8 pad4[0x310]; s32 shadow; u8 pad318[0xcd4]; u8 on_ground; u8 padfed[7]; s32 surface; u8 padff8[0xc8];
    u8 was_on_ground; u8 landed; u8 took_off; u8 unk10c3; u8 unk10c4;
} Mover;

extern s32 av1_fn_00288258(const char *sound, ps2_u128 position, s32 flags, f32 volume, f32 delay);
extern s32 av1_fn_002c6370(s32 names, const char *name, s32 length);
extern s32 av1_g_0042ae8c;
extern const char av1_g_00423fa0[];
extern const char av1_g_00423fb0[];
extern const char av1_g_00424278[];
extern const char av1_g_00426b60[];
extern const char av1_g_00426b68[];
extern const char av1_g_00426b78[];
extern const char av1_g_00426b80[];
extern const char av1_g_00426b90[];
extern const char av1_g_00426ba0[];
extern const char av1_g_00426ba8[];
extern const char av1_g_00426bb8[];
extern const char av1_g_00426bc8[];
extern const char av1_g_00426bd8[];
extern const char av1_g_00426be8[];
extern const char av1_g_00426bf8[];

#define CHARACTER(m) ((const Character *)PS2_PTR((m)->character))
#define SHADOW(m) ((Shadow *)PS2_PTR((m)->shadow))
#define SURFACE(name) av1_fn_002c6370(av1_g_0042ae8c, name, -1)
#define PLAY(name) av1_fn_00288258(name, CHARACTER(self)->position, 0, volume, 0.0f)

/* The speed downwards, in x. */
static __inline__ ps2_u128 falling(ps2_u128 velocity) {
    ps2_u128 v;
    PS2_VU0J_VBC_VF0(sub, y, x, v, velocity);
    return v;
}
static __inline__ f32 clamped(f32 x, f32 low, f32 high) {
    f32 r;
    PS2_FPU_MAX_S(r, x, low);
    PS2_FPU_MIN_S(r, r, high);
    return r;
}

/* Notes whether the mover has just landed or taken off, and plays the landing sound of the surface it fell on. */
void func_001EB498(Mover *self) {
    if (self->was_on_ground == self->on_ground) {
        self->landed = 0;
        self->took_off = 0;
    } else if (self->on_ground) {
        self->landed = 1;
        self->took_off = 0;
    } else {
        self->landed = 0;
        self->took_off = 1;
    }
    self->unk10c3 = 0;
    self->unk10c4 = 0;
    SHADOW(self)->busy = 0;
    if (self->landed) {
        f32 force;

        PS2_VU0J_QMFC2(force, falling(CHARACTER(self)->velocity));

        if (force > 2.0f) {
            f32 volume;
            s32 surface = self->surface;

            force *= 0.1f;
            force += 0.2f;
            volume = clamped(force, 0.0f, 1.0f);


            if (surface == SURFACE(av1_g_00426b60)) PLAY(av1_g_00426b68);
            else if (surface == SURFACE(av1_g_00426b78)) PLAY(av1_g_00426b80);
            else if (surface == SURFACE(av1_g_00423fa0)) PLAY(av1_g_00426b90);
            else if (surface == SURFACE(av1_g_00426ba0)) PLAY(av1_g_00426ba8);
            else if (surface == SURFACE(av1_g_00424278)) PLAY(av1_g_00426bb8);
            else if (surface == SURFACE(av1_g_00426bc8)) PLAY(av1_g_00426bb8);
            else if (surface == SURFACE(av1_g_00426bd8)) PLAY(av1_g_00426be8);
            else if (surface == SURFACE(av1_g_00423fb0)) PLAY(av1_g_00426bf8);
        }
    }
    SHADOW(self)->busy = 0;
}
