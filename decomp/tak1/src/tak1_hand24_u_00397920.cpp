#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

/* A quadword whose first three numbers are a vector. */
typedef union { ps2_u128 quad; Vec3 vector; } Quad;

typedef struct {
    Vec3 color;
    u8 pad0c[0x4c];
    f32 falloff;         /* 0x58 */
} Light;

typedef struct {
    s32 light;           /* address */
    f32 distance;        /* squared */
} NearLight;

/* The lights of one type that are nearest, sorted. */
typedef struct {
    u32 count;
    NearLight near[2];
} LightPair;
typedef struct {
    u32 count;
    NearLight near[3];
} LightTriple;

typedef struct {
    s32 unk_00;
    LightPair ambient;     /* 0x04 */
    LightPair points;   /* 0x18 */
    LightTriple directional;  /* 0x2c */
    u32 chosen;          /* 0x48 */
} LightSet;

/* All lights of the level. */
typedef struct {
    u32 n_static;
    u32 n_moving;        /* 0x04 */
} Lights;

extern "C" {
extern u8 av1_g_00440c20[];        /* Lights */
extern u8 av1_gp_00429a80[16];     /* black */
extern f32 av1_gp_00429a90;  /* beyond this, falloff times squared distance, a light is left out */
extern void av1_fn_00396cb8(const void *color); /* sets the ambient colour */
extern void av1_fn_00396d50(s32 slot, const void *light, f32 scale);
extern void av1_fn_00397be8(void *lights, s32 n);
}

#define LIGHTS ((Lights *)(void *)av1_g_00440c20)
#define LIGHT(near) ((const Light *)PS2_PTR((near).light))

/* The numbers of a vector, and a vector of four numbers. */
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z, f32 w) {
    ps2_u128 v, wy;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(wy, w, y);
    PS2_MMI_PEXTLW_NV(v, wy, v);
    return v;
}
static __inline__ f32 lane_w(ps2_u128 q) { ps2_u128 zw; PS2_MMI_PEXTUW_Z_W2_NV(zw, q); return lane_z(zw); }

/* A vector whose numbers are kept apart. */
struct Vec4 {
    f32 x, y, z, w;
    Vec4(ps2_u128 q) { x = lane_x(q); y = lane_y(q); z = lane_z(q); w = lane_w(q); }
};

static __inline__ ps2_u128 scaled(const Vec3 &v, f32 by) { return vector(v.x * by, v.y * by, v.z * by, 1.0f); }
static __inline__ ps2_u128 sum(const Vec4 &a, const Vec4 &b) { return vector(a.x + b.x, a.y + b.y, a.z + b.z, 1.0f); }
/* Two colours, each scaled by its part, added up. */
static __inline__ ps2_u128 mix(const Vec3 &from, f32 from_part, const Vec3 &to, f32 to_part) {
    Vec4 a(scaled(from, from_part));
    Vec4 b(scaled(to, to_part));
    return sum(a, b);
}

/* Hands the lights that were chosen for an object to the drawing code. `only_near` leaves out point lights
 * that are too far away to matter. */
extern "C" void func_00397920(const LightSet *set, s32 only_near, f32 scale) {
    s32 slot = 0;
    u32 i;

    if (LIGHTS->n_static == 0 && LIGHTS->n_moving == 0) return;
    if (set->ambient.count != 0) {
        if (set->ambient.count >= 2) {
            f32 total = set->ambient.near[0].distance + set->ambient.near[1].distance;
            /* the nearer light counts for more */
            f32 first = set->ambient.near[1].distance / total;
            f32 second = set->ambient.near[0].distance / total;
            ps2_u128 mixed = mix(LIGHT(set->ambient.near[0])->color, first, LIGHT(set->ambient.near[1])->color, second);
            Vec3 color = ((const Quad *)(const void *)&mixed)->vector;
            av1_fn_00396cb8(&color);
        } else {
            Vec3 color = LIGHT(set->ambient.near[0])->color;
            av1_fn_00396cb8(&color);
        }
    } else {
        av1_fn_00396cb8(av1_gp_00429a80);
    }
    for (i = 0; i < set->points.count; i++) {
        if (only_near) {
            const Light *light = LIGHT(set->points.near[i]);
            if (light->falloff * set->points.near[i].distance < av1_gp_00429a90) {
                av1_fn_00396d50(slot, light, scale);
                slot++;
            }
        } else {
            av1_fn_00396d50(slot, LIGHT(set->points.near[i]), scale);
            slot++;
        }
    }
    for (i = 0; i < set->directional.count; i++) {
        av1_fn_00396d50(slot, LIGHT(set->directional.near[i]), scale);
        slot++;
    }
    av1_fn_00397be8(LIGHTS, slot);
}
