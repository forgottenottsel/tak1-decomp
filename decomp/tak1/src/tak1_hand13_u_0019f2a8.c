#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A name in the level script and the number it stands for; the list ends at number 0. */
typedef struct { s32 name; s32 value; } NamedValue;

typedef struct {
    u8 pad000[0x30];
    s32 methods;            /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 position;      /* 0x040 */
    u8 pad050[0x1a0];
    s32 shape_methods;      /* 0x1f0: the collision shape embedded here */
    u8 pad1f4[0xc];
    u8 contact[0x8a];       /* 0x200 */
    u8 has_script;          /* 0x28a */
    u8 pad28b[0x1fd];
    s32 kind;               /* 0x488 */
    u8 pad48c[0x18];
    s32 mode;               /* 0x4a4 */
    s32 effect;             /* 0x4a8 */
    u8 started, waiting;    /* 0x4ac */
    s32 fixed_sound;        /* 0x4b0 */
    s32 sound;              /* 0x4b4 */
    s32 unk4b8, pad4bc;
    ps2_u128 sound_offset;  /* 0x4c0 */
    ps2_u128 sound_origin;  /* 0x4d0 */
    s32 unk4e0, unk4e4;
    f32 radius_squared;     /* 0x4e8 */
} Projectile;

extern s32 av1_fn_00324e30(void *);
extern void av1_fn_0030ba40(void *);
extern void av1_fn_0030ba48(void *, const char *);
extern const char *av1_fn_0030baa0(void *, const char *, const char *);
extern s32 av1_fn_002a8610(const char *, void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_00385298(const char *, const char *);
extern void av1_fn_0019fc88(void *);
extern void av1_fn_002eff90(void *);
extern void av1_fn_002c3768(void *, void *, s32);
extern const char av1_g_00425360[];
extern const char av1_g_00425370[];
extern const char av1_g_00425380[];
extern const char av1_g_00425390[];
extern const char av1_g_004253a0[];
extern const char av1_g_004253a8[];
extern const char av1_g_004253b0[];
extern u8 av1_g_003e33d8[];
extern u8 av1_g_0042cf10[];
extern u8 av1_g_004442a8[];

#define EFFECTS ((const NamedValue *)(const void *)av1_g_003e33d8)
#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define S16_AT(p, o) (*(s16 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

static __inline__ const char *setting(const char *key) {
    return av1_fn_0030baa0(av1_g_0042cf10, key, key);
}

static __inline__ ps2_u128 nowhere(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

/* Half extents of the collision shape. */
static __inline__ s32 extents(Projectile *self) {
    s32 shape = PS2_ADDR(&self->shape_methods);
    s32 methods = self->shape_methods;
    return PS2_CALLFN(s32, (s32), S32_AT(methods, 0x7c))(shape + S16_AT(methods, 0x78));
}

/* Sets the projectile up: sounds, mode and effect come from the level script when it has one. */
s32 func_0019F2A8(Projectile *self) {
    const char *tune, *fixed, *mode, *effect;
    f32 radius, depth;
    s32 methods;

    if (!av1_fn_00324e30(self)) return 0;
    self->unk4e4 = 0;
    self->sound = 0;
    self->fixed_sound = 0;
    self->unk4b8 = 0;
    self->unk4e0 = 0;
    if (self->has_script) {
        av1_fn_0030ba40(av1_g_0042cf10);
        av1_fn_0030ba48(av1_g_0042cf10, av1_g_00425360);
        tune = setting(av1_g_00425370);
        if (tune && *tune) {
            self->sound_offset = nowhere();
            self->sound = av1_fn_002a8610(tune, &self->sound_offset, 0, 0, 0, 0, 0, 0, -1);
        }
        fixed = setting(av1_g_00425380);
        if (fixed && *fixed) {
            self->sound_origin = self->position;
            self->fixed_sound = av1_fn_002a8610(fixed, &self->sound_origin, 0, 0, 0, 0, 0, 0, -1);
        }
        mode = setting(av1_g_00425390);
        self->mode = -1;
        if (mode) {
            if (!av1_fn_00385298(mode, av1_g_004253a0)) {
                self->mode = 0;
            } else if (!av1_fn_00385298(mode, av1_g_004253a8)) {
                self->mode = 3;
            }
        }
        effect = setting(av1_g_004253b0);
        self->effect = -1;
        if (effect) {
            s32 i;
            for (i = 0; EFFECTS[i].value != 0; i++) {
                if (!av1_fn_00385298(effect, (const char *)PS2_PTR(EFFECTS[i].name))) self->effect = EFFECTS[i].value;
            }
            av1_fn_0019fc88(self);
        }
    }
    self->started = 0;
    self->waiting = 1;
    radius = F32_AT(extents(self), 0x10);
    depth = F32_AT(extents(self), 0x18);
    PS2_FPU_MIN_S(radius, radius, depth);
    self->radius_squared = radius * radius;
    av1_fn_002eff90(self);
    methods = self->methods;
    PS2_CALLFN(void, (s32, s32), S32_AT(methods, 0x64))(PS2_ADDR(self) + S16_AT(methods, 0x60), 1);
    self->kind = 5;
    av1_fn_002c3768(av1_g_004442a8, self->contact, 0x20000);
    return 1;
}
