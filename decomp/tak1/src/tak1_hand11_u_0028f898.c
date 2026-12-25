#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3_28f898;
typedef struct { f32 r, g, b, a; } Colour_28f898;

typedef struct { u16 v; } __attribute__((packed)) Count_28f898; /* at an odd address in some files */

enum { LIGHT_POINT_28f898 = 0, LIGHT_DIRECTIONAL_28f898 = 4, LIGHT_SPOT_28f898 = 5 };

typedef struct {
    Colour_28f898 colour;  /* 0x00 */
    u8 pad10[0x18];
    Vec3_28f898 direction; /* 0x28 */
    u8 pad34[0x18];
    u32 kind;              /* 0x4c */
    u8 pad50[0x20];
    u32 flags;             /* 0x70 */
} Light_28f898;

typedef struct {
    u32 count;             /* 0x00 */
    s32 pad04;
    s32 spots;             /* 0x08 */
    s32 directionals;      /* 0x0c */
    s32 points;            /* 0x10 */
    s32 lights;            /* 0x14 */
    u8 pad18[0x14];
    u8 loaded;             /* 0x2c */
    u8 pad2d[7];
    u8 changed;            /* 0x34 */
} Lights_28f898;

extern s32 av1_g_00444360[];
extern const char av1_g_00429a40[];
extern s32 av1_fn_0028d5c0(s32 type, const char *name, s32 archive, s32 a3);

static __inline__ ps2_u128 vec4_28f898(f32 x, f32 y, f32 z, f32 w) {
    ps2_u128 yw, v;
    PS2_MMI_PEXTLW_NV(yw, w, y);
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, yw, v);
    return v;
}

/* Stores a vector as a colour; returns the colour. */
static __inline__ const Colour_28f898 *colour_unpack_28f898(Colour_28f898 *out, ps2_u128 v) {
    ps2_u128 high;
    f32 r, g, b, a;
    PS2_MMI_PROT3W_W1_NV(g, v);
    PS2_MMI_PEXTUW_Z_W2_NV(b, v);
    PS2_MMI_PEXTUW_Z_W2_NV(high, v);
    PS2_MMI_PEXTUW_Z_W2_NV(a, high);
    PS2_MMI_W0_F(r, v);
    out->r = r;
    out->g = g;
    out->b = b;
    out->a = a;
    return out;
}

/* Copies a colour and returns it. */
static __inline__ Colour_28f898 colour_assign_28f898(Colour_28f898 *out, const Colour_28f898 *in) {
    out->r = in->r;
    out->g = in->g;
    out->b = in->b;
    out->a = in->a;
    return *out;
}

static __inline__ Colour_28f898 colour_from_vec_28f898(Colour_28f898 *out, ps2_u128 v) {
    Colour_28f898 in;
    return colour_assign_28f898(out, colour_unpack_28f898(&in, v));
}

/* Files hold colours at half strength, without alpha. */
static __inline__ void brighten_28f898(Light_28f898 *light) {
    colour_from_vec_28f898(&light->colour,
                           vec4_28f898(light->colour.r * 2.0f, light->colour.g * 2.0f, light->colour.b * 2.0f, 1.0f));
}

static __inline__ void vec_set_28f898(Vec3_28f898 *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ f32 vec_length_28f898(const Vec3_28f898 *v) {
    Vec3_28f898 squares;
    const f32 *sq = &squares.x;
    f32 length;
    vec_set_28f898(&squares, v->x * v->x, v->y * v->y, v->z * v->z);
    PS2_FPU_SQRT_S(length, sq[0] + sq[1] + sq[2]);
    return length;
}

static __inline__ Vec3_28f898 vec_scale_28f898(Vec3_28f898 *v, f32 scale) {
    Vec3_28f898 scaled;
    vec_set_28f898(&scaled, v->x * scale, v->y * scale, v->z * scale);
    *v = scaled;
    return *v;
}

static __inline__ void vec_normalize_28f898(Vec3_28f898 *v) {
    f32 scale = 1.0f / vec_length_28f898(v);
    vec_scale_28f898(v, scale);
}

/* Loads the light list of the level once, prepares every light and counts them by kind. */
void func_0028F898(Lights_28f898 *self) {
    s32 file;
    u32 i;

    self->count = 0;
    if (self->loaded) return;
    file = av1_fn_0028d5c0(0x200, av1_g_00429a40, av1_g_00444360[0], 0);
    if (file == 0) return;
    self->lights = file + 4;
    self->count = ((const Count_28f898 *)PS2_PTR(file))->v;
    self->loaded = 1;
    self->changed = 1;
    for (i = 0; i < self->count; i++) {
        Light_28f898 *light = (Light_28f898 *)PS2_PTR(((s32 *)PS2_PTR(self->lights))[i]);
        switch (light->kind) {
        case LIGHT_POINT_28f898:
            light->flags |= 1;
            brighten_28f898(light);
            self->points++;
            break;
        case LIGHT_DIRECTIONAL_28f898:
            light->flags |= 1;
            vec_normalize_28f898(&light->direction);
            brighten_28f898(light);
            self->directionals++;
            break;
        case LIGHT_SPOT_28f898:
            light->flags |= 1;
            brighten_28f898(light);
            self->spots++;
            break;
        }
    }
}
