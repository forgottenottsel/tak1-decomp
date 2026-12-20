#include "ps2_types.h"

extern s32 av1_s9w13s1_fn_0033c3e0(u8 *a0);
extern u8 *av1_s9w13s1_g_00421628;
extern u8 av1_s9w13s1_g_00420f80[];
extern void av1_s9w13s1_fn_0020d418(s32 a0, s32 a1, s32 a2);
extern void av1_s9w13s1_fn_0033b0f8(u8 *a0, s32 a1, f32 f12);

typedef struct {
    s32 a;
    s32 b;
} av1_pmf_t;

void av1_s9w13s1_00115b40(u8 *a0) {
    s32 tmp;
    s32 r;
    u8 *vt;

    tmp = *(s32 *)(av1_s9w13s1_g_00421628 + 0x51e0);
    r = av1_s9w13s1_fn_0033c3e0(a0 + 0x23b30);
    av1_s9w13s1_fn_0020d418(tmp, r - 0x210, 1);
    av1_s9w13s1_fn_0033b0f8(a0 + 0x3e570, 0, 0.2f);
    vt = *(u8 **)(a0 + 0x1a0);
    ((void (*)(u8 *, av1_pmf_t))(size_t)(*(u32 *)(vt + 0x3c4)))(
        a0 + *(s16 *)(vt + 0x3c0), *(av1_pmf_t *)av1_s9w13s1_g_00420f80);
}
