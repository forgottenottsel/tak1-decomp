#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union OPENTAK_MAY_ALIAS { ps2_u128 row[4]; f32 f[16]; } Matrix;

/* The display settings. */
typedef struct {
    s32 width;    /* 0x00 */
    s32 height;   /* 0x04 */
    u8 pad08[0x78];
    u32 z_format; /* 0x80: GS depth buffer format */
} Display;

extern u8 av1_g_003e5700[];
#define DISPLAY ((const Display *)av1_g_003e5700)
extern u8 av1_g_00437170[]; /* from normalised device coordinates to GS coordinates */
extern void av1_fn_003772d0(void *viewport);

static __inline__ void set_identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2(x, 0, m);
}

/* Builds the viewport matrix for the screen size and depth format. */
void func_00256CF0(void) {
    f32 z_max;
    f32 near_z = 10.0f;
    f32 half_width, half_height, scale_z, offset_z;
    Matrix *m;
#if !defined(__mips__)
    z_max = 0.0f; /* retail leaves it unset for any other format */
#endif
    switch (DISPLAY->z_format) {
    case 0x30: /* PSMZ32 */
        z_max = 134217728.0f;
        break;
    case 0x31: /* PSMZ24 */
        z_max = 524287.9375f;
        break;
    case 0x3a: /* PSMZ16S */
        z_max = 2047.9375f;
        break;
    }
    half_width = (f32)DISPLAY->width * 0.5f;
    half_height = (f32)DISPLAY->height * 0.5f;
    scale_z = (near_z - z_max) * 0.5f;
    offset_z = (z_max + near_z) * 0.5f;
    m = (Matrix *)av1_g_00437170;
    set_identity(m);
    m->f[0] = half_width;
    m->f[5] = half_height;
    m->f[10] = scale_z;
    m->f[14] = offset_z;
    m->f[12] = 2048.0f;
    m->f[13] = 2048.0f;
    m->f[15] = 1.0f;
    av1_fn_003772d0(m);
}
