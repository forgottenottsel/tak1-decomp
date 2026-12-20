#include "ps2_types.h"

typedef struct Av1S9W13S4_8 {
    u8 b[8];
} Av1S9W13S4_8;

extern u8 av1_s9w13s4_g_00403ef0[];
extern u8 av1_s9w13s4_g_00403fd8[];
extern u8 av1_s9w13s4_g_00403ff0[];
extern u8 av1_s9w13s4_g_00427258[];
extern u8 av1_s9w13s4_g_00427260[];
extern void av1_s9w13s4_fn_001c2b60(void *a0);

void * av1_s9w13s4_00208d90(void *a0, s32 a1, s32 a2) {
    Av1S9W13S4_8 s1;
    Av1S9W13S4_8 s2;

    *(s32 *)((u8 *)a0 + 0x0) = a1;
    *(s32 *)((u8 *)a0 + 0x8) = a2;
    *(void **)((u8 *)a0 + 0x4) = av1_s9w13s4_g_00403ef0;
    av1_s9w13s4_fn_001c2b60((u8 *)a0 + 0xc);

    s1 = *(Av1S9W13S4_8 *)av1_s9w13s4_g_00427258;
    *(void **)((u8 *)a0 + 0xa0) = av1_s9w13s4_g_00403ff0;
    *(void **)((u8 *)a0 + 0xa4) = a0;
    *(Av1S9W13S4_8 *)((u8 *)a0 + 0xa8) = s1;

    s2 = *(Av1S9W13S4_8 *)av1_s9w13s4_g_00427260;
    *(void **)((u8 *)a0 + 0xb0) = av1_s9w13s4_g_00403fd8;
    *(void **)((u8 *)a0 + 0xb4) = a0;
    *(Av1S9W13S4_8 *)((u8 *)a0 + 0xb8) = s2;
    return a0;
}
