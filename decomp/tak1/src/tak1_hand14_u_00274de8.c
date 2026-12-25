#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00250320(f32 near_distance);
extern void av1_fn_00250330(f32 far_distance);
extern void av1_fn_00250350(f32 fog_start);
extern void av1_fn_00250360(f32 fog_end);
extern void av1_fn_00250370(s32 fog_mode);
extern void av1_fn_00250380(void);
extern void av1_fn_002503a8(s32 mode);
extern void av1_fn_002503b8(f32 density);
extern void av1_fn_002503c8(void);
extern void av1_fn_002752e8(void *self, void *light, void *desc);
extern void av1_fn_002a01f0(void *lights);
extern s32 av1_fn_002a02a8(void *desc);
extern void av1_fn_002a05c0(s32 light);
extern s32 av1_fn_00380e38(void *dst, s32 value, s32 size);

typedef struct { u8 r, g, b, a; } Color;

typedef struct {
    u8 directional;
    u8 enabled;
    u8 pad02[0x22];
} LightSetup;

/* Fog, clear colour and lights of a level. */
typedef struct {
    ps2_u128 clear_color;     /* 0x000 */
    f32 near_distance;        /* 0x010 */
    f32 far_distance;         /* 0x014 */
    f32 fog_density;          /* 0x018 */
    f32 fog_start;            /* 0x01c: share of the far distance */
    f32 fog_end;              /* 0x020 */
    u8 pad024[0x0c];
    ps2_u128 fog_color;       /* 0x030 */
    u8 lights[0x10];          /* 0x040 */
    LightSetup setup[5];      /* 0x050 */
    u8 pad104[0x0c];
    u8 desc[5][0x40];         /* 0x110 */
    s32 light[5];             /* 0x250 */
} Environment;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* An 8-bit colour from a float vector. */
static __inline__ void color_from_vec(Color *out, const ps2_u128 *v) {
    Color c;
    av1_fn_00380e38(&c, 0, 4);
    c.r = (s32)vec_x(*v);
    c.g = (s32)vec_y(*v);
    c.b = (s32)vec_z(*v);
    *out = c;
}

static __inline__ void set_clear_color(Color color) { PS2_CALLFN(void, (Color), PS2_ADDR(av1_fn_002503c8))(color); }
static __inline__ void set_fog_color(Color color) { PS2_CALLFN(void, (Color), PS2_ADDR(av1_fn_00250380))(color); }

/* Sends the fog and clear settings to the renderer and, if asked, creates the enabled lights again. */
void func_00274DE8(Environment *self, s32 with_lights) {
    f32 range = self->far_distance;
    f32 fog_start = range * self->fog_start;
    f32 fog_end = range * self->fog_end;
    f32 far_distance = range;
    if (fog_end <= range) far_distance = fog_end + 100.0f;
    av1_fn_00250320(self->near_distance);
    av1_fn_00250330(far_distance);
    {
        Color color;
        color_from_vec(&color, &self->clear_color);
        set_clear_color(color);
    }
    av1_fn_00250370(1);
    av1_fn_00250350(fog_start);
    av1_fn_00250360(fog_end);
    {
        Color color;
        color_from_vec(&color, &self->fog_color);
        set_fog_color(color);
    }
    av1_fn_002503a8(0);
    av1_fn_002503b8(self->fog_density);
    if (with_lights) {
        s32 count = 0;
        s32 i;
        av1_fn_002a01f0(self->lights);
        for (i = 0; i < 5; i++) {
            if (count < 5 && self->setup[i].enabled == 1) {
                av1_fn_002752e8(self, &self->setup[i], self->desc[count]);
                if (self->light[count] != 0) av1_fn_002a05c0(self->light[count]);
                self->light[count] = av1_fn_002a02a8(self->desc[count]);
                count++;
            }
        }
    }
}
