#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 8 Renderer (-O0 -G8 -fno-common). */

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8;
    u32 fc;
} Av1S8RnObj220EF8;

typedef struct {
    s32 f0;
    u8 f4;
    u8 pad5[11];
} Av1S8RnObj42CB64;

extern Av1S8RnObj42CB64 av1_s8rn_g_0042cb64;

extern s32 av1_s8rn_c_0021c400_iv(void);
extern void av1_s8rn_c_002212a0_vii(s32 a0, s32 a1);

void av1_s8rn_00221d00(void) {
    av1_s8rn_c_002212a0_vii(1, 0xffff);
}

void av1_s8rn_00221d38(void) {
    av1_s8rn_c_002212a0_vii(0, 0xffff);
}

void *av1_s8rn_00220de0(void) {
    if (av1_s8rn_g_0042cb64.f4 == 0U) {
        return NULL;
    }
    return PS2_PTR(av1_s8rn_g_0042cb64.f0);
}

void av1_s8rn_00221428(void) {
    while (av1_s8rn_c_0021c400_iv() != 0) {
    }
}
