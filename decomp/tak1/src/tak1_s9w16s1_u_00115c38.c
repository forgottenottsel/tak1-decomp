#include "ps2_types.h"

extern u8 *av1_s9w16s1_g_00421628;
extern u8 av1_s9w16s1_g_00420f80[];
extern void av1_s9w16s1_fn_0033b0f8(u8 *arg0, s32 arg1, f32 fparg0);

typedef struct {
    u32 a;
    u32 b;
} LocalPair;

void av1_s9w16s1_00115c38(void *arg0) {
    u8 *p;
    u8 *vtable;

    p = *(u8 **)(av1_s9w16s1_g_00421628 + 0x51E0);
    *(u8 *)(p + *(s32 *)(p + 0x44) + 0x4D) = 1;
    av1_s9w16s1_fn_0033b0f8((u8 *)arg0 + 0x3E570, 0, 0.2f);
    vtable = *(u8 **)((u8 *)arg0 + 0x1A0);
    ((void (*)(void *, LocalPair))(size_t)(*(u32 *)(vtable + 0x3C4)))(
        (u8 *)arg0 + *(s16 *)(vtable + 0x3C0),
        *(LocalPair *)(void *)av1_s9w16s1_g_00420f80);
}
