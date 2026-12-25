#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_004283ac;
extern u8 av1_g_00425698[];
extern u8 av1_g_004256a8[];
extern u8 av1_g_004256b8[];
extern u8 av1_g_004256c8[];
extern void av1_fn_0022a950(s32 a0, const char *a1);
extern void av1_fn_0022ad28(s32 a0, const char *a1, s32 a2);
extern void av1_fn_0022adc8(s32 a0, s32 a1);
extern void av1_fn_0022b5c0(s32 a0, const char *a1, const char *a2, void *a3, f32 f, s32 t0, s32 t1, s32 t2, s32 t3);

typedef struct { f32 x; f32 y; f32 z; } V3;
typedef struct { u8 p0[0x140]; f32 r; u8 p1[0x18]; V3 a; u8 p2[4]; V3 b; } En;

void func_001AE3A8(u8 *a0, s32 a1) {
    const char *s = (const char *)av1_g_00425698;
    av1_fn_0022a950(av1_g_004283ac, s);
    av1_fn_0022ad28(av1_g_004283ac, s, a1);
    av1_fn_0022b5c0(av1_g_004283ac, s, (const char *)av1_g_004256a8, a0 + 0x15c, 1.0f, 0, 0, -1, 0);
    av1_fn_0022b5c0(av1_g_004283ac, s, (const char *)av1_g_004256b8, a0 + 0x160, 1.0f, 0, 0, -1, 0);
    av1_fn_0022b5c0(av1_g_004283ac, s, (const char *)av1_g_004256c8, a0 + 0x164, 1.0f, 0, 0, -1, 0);
    av1_fn_0022adc8(av1_g_004283ac, a1);
    ((En *)(void *)a0)->b.x = ((En *)(void *)a0)->a.x;
    ((En *)(void *)a0)->b.y = ((En *)(void *)a0)->a.y;
    ((En *)(void *)a0)->b.z = ((En *)(void *)a0)->a.z;
    av1_fn_0022a950(av1_g_004283ac, s);
    *(f32 *)(a0 + 0x140) = *(f32 *)(a0 + 0x15c);
}
