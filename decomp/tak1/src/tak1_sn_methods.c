#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Byte-Matched C++ Gameplay Methods, 2-Call & Vtable Dispatchers.
 * Compiled with SN Systems ProDG ee-gcc 2.95.3-136 (-O2 -G0 -mno-split-addresses -fno-common).
 */

extern void av1_mc_00157398_v1(void *a0);
extern void av1_mc_001e41e8_v1(void *a0);
extern s32 av1_mc_001e4218_r1(void *a0);
extern void av1_mc_002dd2c8_v1(void *a0);
extern s32 av1_mc_002ee9b0_r1(void *a0);
extern s32 av1_mc_0032d568_r1(void *a0);
extern s32 av1_mc_0034bd00_r1(void *a0);
extern void av1_mc_0034de18_v1(void *a0);
extern s32 av1_mc_00352998_r1(void *a0);
extern void av1_mc_00353c40_v1(void *a0);

s32 av1_mt_00155978(void *a0) { av1_mc_00157398_v1(a0); return av1_mc_0032d568_r1(a0); }
s32 av1_mt_001e41b8(void *a0) { av1_mc_001e41e8_v1(a0); return av1_mc_001e4218_r1(a0); }
s32 av1_mt_002eea58(void *a0) { av1_mc_002dd2c8_v1(a0); return av1_mc_002ee9b0_r1(a0); }
s32 av1_mt_0034b978(void *a0) { av1_mc_0034de18_v1(a0); return av1_mc_0034bd00_r1(a0); }
s32 av1_mt_003529c8(void *a0) { av1_mc_00353c40_v1(a0); return av1_mc_00352998_r1(a0); }
