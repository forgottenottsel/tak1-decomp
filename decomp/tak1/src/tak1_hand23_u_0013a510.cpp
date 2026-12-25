/* Level: creates the effects of a level. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

typedef struct { s32 name; u8 pad4[0x18]; } LevelInfo;
typedef struct { u8 pad0[4]; s32 number; } Level;
typedef struct { u8 pad0[0x24]; f32 fade; } Tracks;
typedef struct { u8 pad0[0x10]; f32 left; f32 right; f32 width; } View;
typedef struct { s64 a; u16 b; u8 c; } Text11;
typedef union { u8 text[0x40]; Text11 start; } Path;
typedef struct {
    u8 pad0[0x21c]; s32 level; u8 pad220[0x17c0]; u8 flare[0x80]; u8 halo[0x54]; u8 sprites[0x20]; s32 shadow; s32 square_shadow;
} World;

extern "C" {
extern void av1_fn_001386d0(void *self, void *name);
extern void *av1_fn_00138790(void *self, void *name, void *suffix);
extern void *av1_fn_00139320(void *self);
extern void av1_fn_0013aa38(void *self);
extern void av1_fn_0013ab30(void *self);
extern s32 av1_fn_0020c658(void *curve, s32 a1, f32 f12, f32 f13);
extern void *av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021a788(void *name);
extern s32 av1_fn_0025d800(void *p);
extern s32 av1_fn_002678b8(void *p);
extern void av1_fn_00267a28(s32 self);
extern s32 av1_fn_00267ba8(s32 self, void *a1, void *name);
extern s32 av1_fn_0026a740(void *p);
extern void av1_fn_0026a8a8(s32 self);
extern void av1_fn_0026ae68(void *self, void *name);
extern void av1_fn_0026aeb0(void *self, void *name, s32 a2);
extern s32 av1_fn_0026c948(void *p);
extern void av1_fn_0026cbb8(s32 self);
extern void av1_fn_0026feb8(void *self, void *name);
extern s32 av1_fn_0026ff00(void *self, void *name, s32 a2, s32 a3);
extern s32 av1_fn_00272930(f32 f12, f32 f13, f32 f14, f32 f15);
extern void av1_fn_00272b40(void *list, void *node);
extern s32 av1_fn_00273bc8(void *p);
extern void av1_fn_00273fa8(s32 self, s32 a1, f32 f12, f32 f13, f32 f14);
extern void av1_fn_00274000(s32 self, s32 a1);
extern void av1_fn_00274020(s32 self, void *name, f32 f12);
extern void av1_fn_002753a0(s32 a0, s32 a1, s32 a2, f32 f12);
extern void av1_fn_00275c50(u32 colour);
extern void av1_fn_00275d00(s32 a0, f32 f12, f32 f13, s32 a1, f32 f14, f32 f15, f32 f16, f32 f17, s32 a2, s32 a3, void *curve);
extern s32 av1_fn_0027a908(void *p);
extern void av1_fn_002a1e50(void *name);
extern void av1_fn_002a2a38(void *callback);
extern void av1_fn_002b4ea0(void *name, s32 count);
extern void *av1_fn_00380ef8(void *dst, const void *src);
extern s32 av1_fn_00385298(const void *a, const void *b);
extern s32 av1_g_00429030;
extern s32 av1_gp_00428c14;
extern s32 av1_gp_00429030;
extern s32 av1_gp_00429034;
extern s32 av1_gp_00429040;
extern s32 av1_gp_004290bc;
extern s32 av1_g_004290bc;
extern s32 av1_g_0042cca4;
extern u8 av1_g_0020ea88[];
extern u8 av1_g_003ded38[];
extern u8 av1_g_003e5700[];
extern u8 av1_g_003f1e98[];
extern u8 av1_g_003f1eb0[];
extern u8 av1_g_003f1ec8[];
extern u8 av1_g_003f1ee0[];
extern u8 av1_g_003f1ef8[];
extern u8 av1_g_00421d00[];
extern u8 av1_g_004221b0[];
extern u8 av1_g_004221b8[];
extern u8 av1_g_004221c8[];
extern u8 av1_g_004221d8[];
extern u8 av1_g_004221e0[];
extern u8 av1_g_004221f0[];
extern u8 av1_g_00422200[];
extern u8 av1_g_00422208[];
extern u8 av1_g_00444350[];

}
#define LEVEL(w) ((Level *)PS2_PTR((w)->level))
#define LEVELS ((const LevelInfo *)(const void *)av1_g_003ded38)
#define VIEW ((const View *)(const void *)av1_g_003e5700)
#define TRACKS ((Tracks *)PS2_PTR(av1_g_004290bc))

struct Curve {
    u8 pad0[0xc];
    s32 unkc;
    s32 pad10;
    Curve(f32 a, f32 b) : unkc(0) { av1_fn_0020c658(this, 5, a, b); }
};
static __inline__ void path_start(Path *p, const Text11 *s) {
    p->start.a = s->a;
    p->start.b = s->b;
    p->start.c = s->c;
}

/* Creates a level's effects: weather, foot tracks, particles, sun flare and shadows. */
extern "C" s32 func_0013A510(World *self) {
    u8 name[0x100];
    void *sprites;
    void *flare;
    void *particles;
    void *text;

    switch (LEVEL(self)->number) {
    case 13:
        av1_fn_002753a0(0x14, 15, 0, 0.25f);
        av1_fn_00275c50(0x80606060);
        av1_fn_00275d00(0, 0.5f, 0.5f, 0, 0.5f, 0.0f, 0.0f, 0.0f, 1, 0, PS2_NEW Curve(0.6667f, 0.011f));
        av1_fn_00275d00(1, 0.5f, 0.5f, 0, 0.5f, 0.0f, 0.0f, 0.0f, 1, 0, PS2_NEW Curve(2.0f, 0.011f));
        av1_gp_004290bc = av1_fn_00273bc8(av1_fn_0021d158(0x2c));
        av1_fn_00273fa8(av1_gp_004290bc, 2, 0.025f, 0.07f, 8.0f);
        av1_fn_00274000(av1_g_004290bc, 30);
        TRACKS->fade = 40.0f;
        av1_fn_00274020(av1_g_004290bc, av1_g_003f1e98, 1.0f);
        break;
    case 17:
        av1_gp_004290bc = av1_fn_00273bc8(av1_fn_0021d158(0x2c));
        av1_fn_00273fa8(av1_gp_004290bc, 2, 0.025f, 0.07f, 8.0f);
        av1_fn_00274000(av1_g_004290bc, 30);
        TRACKS->fade = 40.0f;
        av1_fn_00274020(av1_g_004290bc, av1_g_003f1eb0, 1.0f);
        break;
    default:
        av1_gp_004290bc = 0;
        break;
    }

    av1_fn_0026ae68(self->halo, av1_g_003f1ec8);
    sprites = self->sprites;
    av1_fn_001386d0(self, name);
    text = av1_fn_00139320(self);
    av1_fn_00380ef8(name, text);
    av1_fn_0026aeb0(self->halo, name, 0);
    av1_fn_00272b40(sprites, self->halo);

    particles = PS2_PTR(LEVELS[LEVEL(self)->number].name);
    if (av1_fn_00385298(particles, av1_g_004221b0)) {
        Path path;
        path_start(&path, (const Text11 *)(const void *)av1_g_004221b8);
        av1_fn_00380ef8(path.text, particles);
        av1_fn_00380ef8(path.text, av1_g_004221c8);
        av1_fn_00380ef8(path.text, av1_g_004221d8);
        av1_fn_002a1e50(path.text);
    }
    av1_fn_002a2a38(av1_g_0020ea88);
    switch (LEVEL(self)->number) {
    case 6:
        av1_fn_002b4ea0(av1_g_004221e0, 5);
        break;
    case 7:
        av1_fn_002b4ea0(av1_g_004221e0, 10);
        break;
    case 18:
        av1_fn_002b4ea0(av1_g_004221f0, 10);
        break;
    }

    av1_fn_00272930(VIEW->width, 1.3333334f, VIEW->left, VIEW->right);
    flare = self->flare;
    av1_fn_00138790(self, name, av1_g_00422200);
    av1_fn_00380ef8(name, av1_g_00421d00);
    if (av1_fn_0021a788(name)) av1_fn_0026feb8(flare, av1_g_003f1ee0);
    text = av1_fn_00138790(self, name, av1_g_00422200);
    av1_fn_0026ff00(flare, text, 0, 0);
    av1_fn_00272b40(self->sprites, flare);
    av1_fn_0013aa38(self);
    av1_fn_0013ab30(self);

    av1_gp_00429030 = av1_fn_002678b8(av1_fn_0021d158(0x20));
    av1_fn_00267a28(av1_gp_00429030);
    self->square_shadow = av1_fn_00267ba8(av1_g_00429030, av1_g_00444350, av1_g_003f1ef8);
    self->shadow = av1_fn_00267ba8(av1_g_00429030, av1_g_00444350, av1_g_00422208);
    av1_gp_00429034 = av1_fn_0026a740(av1_fn_0021d158(0x24));
    av1_fn_0026a8a8(av1_gp_00429034);
    av1_gp_00429040 = av1_fn_0026c948(av1_fn_0021d158(0x2d0));
    av1_fn_0026cbb8(av1_gp_00429040);
    av1_gp_00428c14 = av1_fn_0025d800(av1_fn_0021d158(0x38));
    av1_g_0042cca4 = av1_fn_0027a908(av1_fn_0021d158(0x10));
    return 1;
}
