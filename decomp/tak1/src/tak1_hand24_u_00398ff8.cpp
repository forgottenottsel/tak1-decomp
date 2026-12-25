#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z, w; } Vec4;

typedef struct __attribute__((aligned(16))) {
    u32 on;
    u32 lit;             /* 0x04 */
    u32 mask;            /* 0x08 */
    u32 is_point;        /* 0x0c: a point light, otherwise directional */
    f32 falloff;         /* 0x10 */
    u8 pad14[0xc];
    Vec4 place;          /* 0x20: position, or direction */
    Vec4 view_place;     /* 0x30 */
    Vec4 diffuse;        /* 0x40 */
    Vec4 ambient;        /* 0x50 */
    Vec4 specular;       /* 0x60 */
} LightState;

typedef struct __attribute__((aligned(16))) {
    u32 on;
    u8 pad04[0xc];
    Vec4 color;          /* 0x10 */
} AmbientState;

typedef struct {
    LightState lights[6];
    AmbientState ambient; /* 0x2a0 */
} Lighting;

typedef struct {
    u8 pad00[0x30];
    Lighting now;        /* 0x30 */
} DrawState;

extern "C" {
extern s32 av1_gp_0042c2b8; /* lighting is switched on */
extern u8 av1_g_00458600[]; /* DrawState */
extern u8 av1_g_00458f80[]; /* Lighting: kept while lighting is switched off */
}

#define DRAW ((DrawState *)(void *)av1_g_00458600)
#define KEPT ((Lighting *)(void *)av1_g_00458f80)

/* Switches lighting off or on again. While it is off the lights are black and the ambient colour is
 * white; what they were is kept. */
extern "C" void func_00398FF8(void) {
    av1_gp_0042c2b8 = av1_gp_0042c2b8 != 1;
    if (av1_gp_0042c2b8) {
        for (s32 i = 0; i < 6; i++) {
            if (DRAW->now.lights[i].on) {
                DRAW->now.lights[i] = KEPT->lights[i];
                DRAW->now.lights[i].on = 1;
            }
        }
        if (DRAW->now.ambient.on) {
            DRAW->now.ambient = KEPT->ambient;
            DRAW->now.ambient.on = 1;
        }
    } else {
        for (s32 i = 0; i < 6; i++) {
            if (DRAW->now.lights[i].on) KEPT->lights[i] = DRAW->now.lights[i];
        }
        KEPT->ambient = DRAW->now.ambient;
        for (s32 i = 0; i < 6; i++) {
            DRAW->now.lights[i].ambient.x = DRAW->now.lights[i].ambient.y = DRAW->now.lights[i].ambient.z = DRAW->now.lights[i].ambient.w = 0.0f;
            DRAW->now.lights[i].specular.x = DRAW->now.lights[i].specular.y = DRAW->now.lights[i].specular.z = DRAW->now.lights[i].specular.w = 0.0f;
            DRAW->now.lights[i].diffuse.x = DRAW->now.lights[i].diffuse.y = DRAW->now.lights[i].diffuse.z = DRAW->now.lights[i].diffuse.w = 0.0f;
        }
        DRAW->now.ambient.color.x = DRAW->now.ambient.color.y = DRAW->now.ambient.color.z = DRAW->now.ambient.color.w = 128.0f;
    }
}
