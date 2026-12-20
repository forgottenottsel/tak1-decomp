#include "ps2_types.h"

extern u8 av1_s9w16s1_g_00425800[];

typedef struct {
    u32 a;
    u32 b;
} LocalPair;

void av1_s9w16s1_001b3e18(void *arg0) {
    LocalPair tmp;
    u8 buf[32];
    u8 *sub;
    u8 *vtable;
    u8 *outer;

    tmp = *(LocalPair *)(void *)av1_s9w16s1_g_00425800;
    sub = (u8 *)arg0 + 0xC0;
    *(void **)(sub + 8) = arg0;
    *(LocalPair *)(void *)((u8 *)arg0 + 0xCC) = tmp;
    *(void **)(*(u8 **)arg0 + 0x418) = sub;
    *(u32 *)(buf + 0x10) = 0;
    outer = *(u8 **)(*(u8 **)arg0 + 0x418);
    vtable = *(u8 **)(outer + 4);
    ((void (*)(void *, void *))(size_t)(*(u32 *)(vtable + 0xC)))(
        outer + *(s16 *)(vtable + 8),
        buf);
}
