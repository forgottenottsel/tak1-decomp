#include "ps2_types.h"

extern s32 av1_s9w13s5_fn_00140670(void *a0, s32 a1);
extern u8 *av1_s9w13s5_g_0042ad84;
extern u32 av1_s9w13s5_fn_002c7398(const u8 *p);
extern u8 av1_s9w13s5_g_00434930[];
extern void av1_s9w13s5_fn_00140518();
extern void av1_s9w13s5_fn_00140840(void *a0, u32 a1);
extern void av1_s9w13s5_fn_001429a0(void *a0);
extern void av1_s9w13s5_fn_00142a48(void *a0, s32 a1);
extern u32 av1_s9w13s5_fn_002c72c8(u8 *a0, u32 a1);
extern void av1_s9w13s5_fn_002df280(u8 *a0);

typedef struct {
    u8 pad[0xb0];
} av1_s9w13s5_00140e80_elem;

typedef struct {
    s32 f0;
    s32 f4;
} av1_s9w13s5_00140e80_g;

void av1_s9w13s5_00140e80(void *arg0) {
    av1_s9w13s5_00140e80_g *g;
    s32 saved;
    av1_s9w13s5_00140e80_elem *elem;
    s32 idx;

    g = (av1_s9w13s5_00140e80_g *)av1_s9w13s5_g_00434930;
    saved = g->f4;
    g->f4 = 0x63;
    elem = *(av1_s9w13s5_00140e80_elem **)((u8 *)arg0 + 0x2c);
    av1_s9w13s5_fn_00140518();
    idx = av1_s9w13s5_fn_00140670(arg0, g->f4);
    *(u8 *)((u8 *)arg0 + 0x48) = 1;
    *(u8 *)((u8 *)arg0 + 0x49) = 0;
    elem += idx;
    *(av1_s9w13s5_00140e80_elem **)((u8 *)arg0 + 0x20) = elem;
    av1_s9w13s5_fn_00140840(arg0, *(u32 *)((u8 *)elem + 4));
    av1_s9w13s5_fn_002c7398(*(u8 **)((u8 *)arg0 + 0x1c) + *(s32 *)(*(u8 **)((u8 *)arg0 + 0x20) + 0x68));
    *(u32 *)((u8 *)arg0 + 0x18) = av1_s9w13s5_fn_002c72c8(
        *(u8 **)((u8 *)arg0 + 0x1c) + *(s32 *)(*(u8 **)((u8 *)arg0 + 0x20) + 0x68),
        *(u32 *)((u8 *)arg0 + 0x18));
    *(s32 *)((u8 *)arg0 + 0x14) = 1;
    av1_s9w13s5_fn_00142a48(arg0, 0x10000000);
    av1_s9w13s5_fn_001429a0(arg0);
    *(u8 *)((u8 *)arg0 + 0x48) = 0;
    av1_s9w13s5_fn_00140518(arg0);
    av1_s9w13s5_fn_002df280(av1_s9w13s5_g_0042ad84 + 0x14);
    g->f4 = saved;
}
