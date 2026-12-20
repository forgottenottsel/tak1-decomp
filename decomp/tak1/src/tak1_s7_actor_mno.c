#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.1 Actor / Protagonist / AI / Combat (-G0 -mno-split-addresses -fno-common). */

#if defined(__mips__)
#define AV1_S7M_RD_U32(p) (*(u32 *)(p))
#define AV1_S7M_INT2PTR(x) ((void *)(x))
#else
#include <string.h>
static inline u32 av1_s7m_rd_u32(const void *p) {
    u32 v;
    memcpy(&v, p, sizeof(v));
    return v;
}
#define AV1_S7M_RD_U32(p) av1_s7m_rd_u32((p))
#define AV1_S7M_INT2PTR(x) ((void *)(uintptr_t)(x))
#endif

extern u32 av1_s7ac_g_0042820c;
extern s32 av1_s7ac_g_0042c860;
extern s32 av1_s7ac_g_0042c864;
extern u8 av1_s7ac_g_0042c980[];

extern void av1_s7ac_001c02a8(void *a0, void *a1, s32 a2, f32 f0);
extern void av1_s7ac_00227370(u32 a0, f32 f0, f32 f1, f32 f2);
extern void av1_s7ac_002bdf98(void *a0, void *a1, void *a2);
extern void *av1_s7ac_002be098(void *a0, void *a1);
extern f32 av1_s7ac_002be0f8(void *a0, void *a1);

void av1_s7ac_00160470(void *self, void *a1) {
    u32 *p = (u32 *)av1_s7ac_002be098(self, a1);
    if (p != NULL) {
        av1_s7ac_002bdf98(self, a1, AV1_S7M_INT2PTR(((s32)AV1_S7M_RD_U32(p) & av1_s7ac_g_0042c864) == av1_s7ac_g_0042c860));
    } else {
        av1_s7ac_002bdf98(self, a1, NULL);
    }
}

void av1_s7ac_0016c1d8(void *self, void *a1) {
    f32 f0 = av1_s7ac_002be0f8(self, a1);
    f32 f1 = av1_s7ac_002be0f8(self, a1);
    f32 f2 = av1_s7ac_002be0f8(self, a1);
    av1_s7ac_00227370(av1_s7ac_g_0042820c, f2, f1, f0);
}

void av1_s7ac_001c1ae0(void *self) {
    av1_s7ac_001c02a8(self, av1_s7ac_g_0042c980, 38, 5.0f);
    av1_s7ac_001c02a8(self, av1_s7ac_g_0042c980, 39, 5.0f);
}
