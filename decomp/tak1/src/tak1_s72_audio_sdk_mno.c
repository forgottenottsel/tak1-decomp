#include "ps2_types.h"
#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 7.2 Sony SDK split unit: ee-gcc -O2 -G8 -fno-common -mno-split-addresses */

typedef struct Av1S72AsDmaVec {
    f32 x;
    f32 y;
    f32 z;
} Av1S72AsDmaVec;

extern f32 av1_s72as_gp_004289e8;
extern f32 av1_s72as_004289ec[3];
extern f32 av1_s72as_004289f0[3];
extern f32 av1_s72as_004289f4[3];
extern u32 av1_s72as_gp_00428afc;
extern void av1_s72as_00399b80_ext(void *p);

/* 0x00396cb8 (152 B) */
void av1_s72as_00396cb8(const Av1S72AsDmaVec *in) {
    Av1S72AsDmaVec v;
    f32 arr[4];
#if !defined(__mips__)
    const void *src_ptr = (const void *)(uintptr_t)in;
    if (in == NULL) {
        return;
    }
    memcpy(&v, src_ptr, sizeof(v));
#else
    v = *in;
#endif
    av1_s72as_004289f4[0] = 1.0f;
    av1_s72as_gp_00428afc = 1U;
    arr[0] = v.x * 64.0f;
    arr[1] = v.y * 64.0f;
    arr[2] = v.z * 64.0f;
    arr[3] = 128.0f;
    av1_s72as_gp_004289e8 = v.x;
    av1_s72as_004289ec[0] = v.y;
    av1_s72as_004289f0[0] = v.z;
    av1_s72as_00399b80_ext(arr);
}
