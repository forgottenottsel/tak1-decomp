#include "ps2_types.h"

extern s32 av1_g_00223130(void);
extern s32 av1_g_0042cb8c[2];
extern s32 av1_gp_00428064;
extern s32 av1_gp_0042cb8c;
extern u32 av1_fn_002235a0(s32 (*fn)(void));
extern void av1_fn_00223680(void);

void func_002231D8(void) { if (av1_gp_00428064 == 0) { u32 r = av1_fn_002235a0(av1_g_00223130); av1_gp_0042cb8c = av1_g_0042cb8c[0] + (s32)r; av1_fn_00223680(); av1_fn_00223680(); av1_fn_00223680(); } }
