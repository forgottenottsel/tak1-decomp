#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { GLYPHS = 256 };

/* A letter as it is stored in the file: a box in the texture, in pixels, and sizes in 16.16 fixed point. */
typedef struct {
    s16 left, top, right, bottom;
    s32 x, y, width, height, advance;
} StoredGlyph;

typedef struct {
    StoredGlyph glyphs[GLYPHS];
    s32 metrics[5];
} StoredFont;

typedef struct {
    f32 left, top, right, bottom;   /* 0 to 1 across the texture */
    f32 x, y, width, height, advance;
} Glyph;

typedef struct {
    s32 textures;       /* 0x0000 */
    s32 unknown04;
    f32 width;          /* 0x0008: size of the texture */
    f32 height;
    StoredFont stored;  /* 0x0010 */
    Glyph glyphs[GLYPHS]; /* 0x1c24 */
    f32 metrics[5];     /* 0x4024 */
} Font;

typedef struct { u8 state[0x20]; } File;

extern void av1_fn_00335588(void *self);
extern void av1_fn_002866f8(void *file);
extern void av1_fn_00286720(void *file, s32 flags);
extern s32 av1_fn_00286830(void *file, const char *name, s32 a, s32 b);
extern s32 av1_fn_00286d38(void *file, void *to, s32 size);
extern s32 av1_fn_00286a30(void *file);
extern const char *av1_fn_00343040(const char *format, const char *name);
extern s32 av1_fn_0028c110(const char *name, s32 a, s32 b);
extern s32 av1_fn_0028d5c0(s32 type, const char *name, s32 textures, s32 a);
extern s32 av1_fn_00253cd0(s32 resource, s32 a);
extern u32 av1_fn_0025c840(s32 texture);
extern u32 av1_fn_0025c9a0(s32 texture);
extern const char av1_g_0042b8b0[];
extern const char av1_g_0042b8b8[];
extern const char av1_g_0042b8c0[];

/* 16.16 fixed point to a number. */
#define from_fixed(fixed) ((fixed) * (1.0f / 65536.0f))

/* Loads a font by name: its letters and its texture. Returns whether the texture was found. */
s32 func_00335178(Font *self, const char *name) {
    File file;
    s32 loaded, i;

    av1_fn_00335588(self);
    av1_fn_002866f8(&file);
    if (!av1_fn_00286830(&file, av1_fn_00343040(av1_g_0042b8b0, name), 0, 0)) {
        av1_fn_00286720(&file, 2);
        return 0;
    }
    loaded = 0;
    av1_fn_00286d38(&file, &self->stored, sizeof(StoredFont));
    av1_fn_00286a30(&file);
    self->textures = av1_fn_0028c110(av1_fn_00343040(av1_g_0042b8b8, name), 0, 0);
    if (self->textures != 0) {
        s32 resource = av1_fn_0028d5c0(0x82, av1_g_0042b8c0, self->textures, 0);
        if (resource == 0) resource = av1_fn_0028d5c0(0x86, av1_g_0042b8c0, self->textures, 0);
        if (resource != 0) {
            s32 texture = av1_fn_00253cd0(resource, 0);
            self->width = av1_fn_0025c840(texture);
            self->height = av1_fn_0025c9a0(texture);
            loaded = 1;
        }
    }
    /* Center the digits in the width of a zero, so that numbers line up. */
    for (i = '0'; i <= '9'; i++) {
        s32 margin = (self->stored.glyphs['0'].width - self->stored.glyphs[i].width) >> 1;
        self->stored.glyphs[i].x += margin;
        self->stored.glyphs[i].advance += margin;
    }
    for (i = 0; i < GLYPHS; i++) {
        self->glyphs[i].left = self->stored.glyphs[i].left / self->width;
        self->glyphs[i].right = self->stored.glyphs[i].right / self->width;
        self->glyphs[i].top = self->stored.glyphs[i].top / self->height;
        self->glyphs[i].bottom = self->stored.glyphs[i].bottom / self->height;
        self->glyphs[i].x = from_fixed(self->stored.glyphs[i].x);
        self->glyphs[i].y = from_fixed(self->stored.glyphs[i].y);
        self->glyphs[i].width = from_fixed(self->stored.glyphs[i].width);
        self->glyphs[i].height = from_fixed(self->stored.glyphs[i].height);
        self->glyphs[i].advance = from_fixed(self->stored.glyphs[i].advance);
    }
    self->metrics[0] = from_fixed(self->stored.metrics[0]);
    self->metrics[1] = from_fixed(self->stored.metrics[1]);
    self->metrics[2] = from_fixed(self->stored.metrics[2]);
    self->metrics[3] = from_fixed(self->stored.metrics[3]);
    self->metrics[4] = from_fixed(self->stored.metrics[4]);
    self->unknown04 = 0;
    av1_fn_00286720(&file, 2);
    return loaded;
}
