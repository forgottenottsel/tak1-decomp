#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { MOST_MEMORY = 0x2000000 };

extern s32 av1_fn_002215d8(void);
extern void *malloc(__SIZE_TYPE__ size);
extern void av1_fn_00383290(void *block);
extern void av1_fn_0021c9a0(void);
extern s32 av1_fn_0021cb00(s32 start, s32 size, s32 a2, void *a3, s32 a4, s32 a5);
extern u32 av1_fn_0021cfe8(s32 heap);
extern s32 av1_fn_0021ead0(s32 heap);
extern void av1_fn_002174f0(const void *format, ...);
extern s32 av1_gp_00427db0;
extern s32 av1_g_003e53c0[]; /* size of the main heap */
extern s32 av1_g_003e53c8[]; /* where it starts */
extern s32 av1_g_003e53c4[];
extern s32 av1_g_003e53cc[]; /* the main heap */
extern u8 av1_g_003e53d0[];
extern u8 av1_g_0040d7a0[];

/* Makes the main heap from the largest block malloc will give, found by halving the step; returns 0 when there is none. */
s32 func_00219D70(void) {
    s32 size;
    s32 found;
    s32 largest;
    s32 step;
    if (av1_fn_002215d8()) return 1;
    size = MOST_MEMORY;
    found = 0;
    av1_g_003e53c8[0] = PS2_ADDR(malloc(size));
    if (av1_g_003e53c8[0] == 0) {
        largest = -1;
        step = size / 2;
        while (step > 0x10) {
            if (av1_g_003e53c8[0] != 0) {
                av1_fn_00383290(PS2_PTR(av1_g_003e53c8[0]));
                largest = size;
                size += step;
            } else {
                size -= step;
            }
            av1_g_003e53c8[0] = PS2_ADDR(malloc(size));
            step /= 2;
            if (found == 0) found = av1_g_003e53c8[0];
        }
        if (av1_g_003e53c8[0] == 0) {
            size = largest;
            av1_g_003e53c8[0] = PS2_ADDR(malloc(largest));
        }
    }
    av1_g_003e53c0[0] = size;
    if (av1_g_003e53c8[0] == 0) return 0;
    av1_fn_0021c9a0();
    av1_g_003e53cc[0] = av1_fn_0021cb00(av1_g_003e53c8[0], av1_g_003e53c0[0], 0, &av1_gp_00427db0, av1_g_003e53c4[0], 0);
    av1_g_003e53d0[0] = 1;
    av1_fn_0021cfe8(av1_g_003e53cc[0]);
    av1_fn_002174f0(av1_g_0040d7a0, av1_g_003e53c8[0], av1_g_003e53c8[0] + av1_g_003e53c0[0] - 1, av1_g_003e53c0[0],
                    av1_g_003e53c4[0], av1_fn_0021ead0(av1_g_003e53cc[0]));
    return 1;
}
