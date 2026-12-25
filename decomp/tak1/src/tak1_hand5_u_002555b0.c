#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;
extern u8 av1_g_003e5700[];
extern void av1_fn_00255bb0(u8 a0, u8 a1, u8 a2, u8 a3);
extern s32 av1_g_0042cc38;
extern s32 av1_g_0042cc40;
extern s32 av1_g_0042cc3c;
extern s32 av1_g_0042cc54;

typedef struct {
    s32 w;
    s32 h;
} Screen_2555b0;
#define SCREEN(p) ((Screen_2555b0 *)(void *)(p))

static __inline__ void PUSH(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    pk = (i << 4) + av1_gp_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_gp_00428ad0 = i + 1;
}

void func_002555B0(void) {
    u8 *g;
    PUSH(0x8000000044UL, 0x42);
    g = av1_g_003e5700;
    PUSH((u64)(*(u32 *)(g + 0x5c) >> 5) | ((u64)*(u32 *)(g + 0x80) << 24) | 0x100000000UL, 0x4e);
    PUSH(0x30000, 0x47);
    /* Offset that centres the screen in the 4096-unit drawing area. */
    PUSH((s64)(((0x1000 - SCREEN(g)->w) / 2) << 4) | ((u64)(((0x1000 - SCREEN(g)->h) / 2) << 4) << 32), 0x18);
    PUSH(((u64)(*(s32 *)(g + 0x94) - 1) << 32 >> 16) | ((u64)(*(s32 *)(g + 0x98) - 1) << 48), 0x40);
    PUSH(0, 0x14);
    PUSH(0x8000000080UL, 0x3b);
    PUSH(5, 8);
    PUSH(0, 0x45);
    av1_fn_00255bb0(0x80, 0x80, 0x80, 0x80);
    av1_g_0042cc38 = 0;
    av1_g_0042cc40 = 0x200;
    av1_g_0042cc3c = 0;
    av1_g_0042cc54 = 0;
}
