#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

extern "C" {
extern u8 av1_g_00437758[]; /* texture corners: four (u, v) pairs */
}

struct Vector { f32 x, y, z, w; Vector() {} };
struct Uv { f32 u, v; Uv() {} };

struct Quad {
    u8 pad_00[0x30];
    s32 mesh;           /* 0x30 */
    u8 pad_34[0xc];
    Vector corners[4];  /* 0x40 */
    Uv texture[4];      /* 0x80 */
    Quad();
};

inline Quad::Quad() {
    mesh = 0;
    for (u32 i = 0; i < 4; i++) texture[i] = ((const Uv *)(const void *)av1_g_00437758)[i];
}

/* The constructor of a textured quad. */
extern "C" void *func_0026F8D0(void *self) { return new (self) Quad(); }
