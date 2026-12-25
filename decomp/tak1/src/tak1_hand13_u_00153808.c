#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const char av1_g_004230a0[]; /* "Replace\\%s.dbl" */
extern const char av1_g_004230b0[]; /* "Splash" */
extern const char av1_g_004230b8[]; /* "%s.mdb" */
extern const char av1_g_003f3a40[]; /* "Environ\\WaterEffects" */
extern const u8 av1_g_00433b30[];
extern s32 av1_gp_00423060;
extern s32 av1_gp_00423090;
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern s32 av1_fn_0028c280(const char *path);
extern s32 av1_fn_001525f8(const char *type);
extern s32 av1_fn_001524d8(const char *type);
extern void av1_fn_00152578(u32 *bits, const char *type);
extern void av1_fn_002dca58(s32 self, ps2_u128 position, const void *facing);
extern void av1_fn_00324dc0(s32 self, s32 name);
extern void av1_fn_002eff90(s32 self);
extern void av1_fn_0032a160(s32 self, const void *colour);
extern s32 av1_fn_00253cc0(void);
extern s32 av1_fn_00254738(s32 a0);
extern void av1_fn_00252ed8(s32 a0);
extern s32 av1_fn_002dcb50(s32 self, const char *folder, const char *name, s32 a3, s32 a4, s32 a5, s32 a6);
extern void av1_fn_002dcc10(s32 self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_0032a688(s32 self, f32 time);
extern void av1_fn_0032a6a8(s32 self, s32 a1, f32 to, f32 time);
extern void av1_fn_0032fa10(s32 self, s32 on);
extern void av1_fn_002dc8b8(s32 self, f32 dt);
extern s32 av1_fn_002a2f48(const char *name, const void *pos, const void *speed, s32 a3, s32 a4, f32 delay, f32 volume, s32 a7, f32 pitch,
                           f32 range, s32 a10, s32 a11, s32 a12);

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))
#define U16AT(o, n) (*(u16 *)PS2_PTR((o) + (n)))
#define U8AT(o, n) (*(u8 *)PS2_PTR((o) + (n)))
#define F32AT(o, n) (*(f32 *)PS2_PTR((o) + (n)))
#define VTBL(o) S32AT(o, 0x30)
#define VFN(ret, args, o, n) PS2_CALLFN(ret, args, S32AT(VTBL(o), (n) + 4))
#define VTHIS(o, n) ((o) + *(s16 *)PS2_PTR(VTBL(o) + (n)))
#define MODEL(o) S32AT(o, 0xa4)

/* 3x3 matrix, one row after the other: right, up, forward. */
static __inline__ void matrix3_identity(f32 *m) {
    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
}
/* Gives a model its own animation state when it has none yet. */
static __inline__ void need_animation(s32 model) {
    if (S32AT(model, 0x90) == 0) S32AT(model, 0x90) = av1_fn_00254738(av1_fn_00253cc0());
}

static __inline__ void set_animation_speed(s32 animation, f32 speed) {
    F32AT(animation, 0x24) = speed;
    av1_fn_00252ed8(animation);
}

/* Makes the splash effect of one kind of water at a point and plays its sound. 0 when there is no such effect. */
s32 func_00153808(s32 unused, s32 kind, ps2_u128 position) {
    const char *const *names = (const char *const *)PS2_PTR(PS2_ADDR(&av1_gp_00423060));
    const char *const *sounds = (const char *const *)PS2_PTR(PS2_ADDR(&av1_gp_00423090));
    char path[100];
    s32 splash;
    (void)unused;
    av1_fn_003821d0(path, av1_g_004230a0, names[kind]);
    if (!av1_fn_0028c280(path)) return 0;
    splash = av1_fn_001525f8(av1_g_004230b0);
    if (splash == 0) return 0;
    {
        f32 facing[9];
        u32 type_bits[4];
        char model[100];
        ps2_u128 colour;
        matrix3_identity(facing);
        av1_fn_002dca58(splash, position, facing);
        av1_fn_00324dc0(splash, PS2_ADDR(names[kind]));
        VFN(s32, (s32), splash, 0x168)(VTHIS(splash, 0x168));
        S32AT(splash, 0x268) = av1_fn_001524d8(av1_g_004230b0);
        av1_fn_00152578(type_bits, av1_g_004230b0);
        S32AT(splash, 0x10) |= type_bits[0];
        av1_fn_002eff90(splash);
        U16AT(MODEL(splash), 2) |= 0x400;
        U16AT(MODEL(splash), 2) |= 0x2000;
        U8AT(MODEL(splash), 1) |= 2;
        colour = ((const ps2_u128 *)(const void *)av1_g_00433b30)[kind];
        av1_fn_0032a160(splash, &colour);
        need_animation(MODEL(splash));
        set_animation_speed(S32AT(MODEL(splash), 0x90), 0.5f);
        av1_fn_003821d0(model, av1_g_004230b8, names[kind]);
        av1_fn_002dcb50(splash, av1_g_003f3a40, model, 0, 0, 0, 0xffff);
        av1_fn_002dcc10(splash, 0, 0x20, 1, 0, 0);
        av1_fn_0032a688(splash, 0.0f);
        av1_fn_0032a6a8(splash, 0, 1.0f, 0.1f);
        F32AT(splash, 0x480) = 0.1f;
        av1_fn_0032fa10(splash, 1);
        av1_fn_002dc8b8(splash, 0.5f);
        av1_fn_002a2f48(sounds[kind], &position, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
    }
    return 1;
}
