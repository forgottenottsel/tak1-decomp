#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_00441308[];
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern s32 av1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0021f030(void *a0, s32 a1);
extern void av1_fn_0021f078(void *a0, s32 a1, s32 a2, s32 a3);

typedef struct {
    s32 count;
    s32 items;
    s32 head;
    u8 pad0c[0x24];
    f32 f30;
    f32 f34;
    f32 f38;
    u8 pad3c[0xc];
    f32 f48;
    u8 f4c;
    u8 pad4d[7];
} Mgr2A0058;

#define G ((Mgr2A0058 *)(void *)av1_g_00441308)

void func_002A0058(s32 count) {
    s32 p;

    av1_fn_00380e38(G, 0, 0x54);
    G->count = count;
    G->items = av1_fn_0021ca78(count << 7, 0x10, 0);
    av1_fn_0021f030(&G->head, 0);
    av1_fn_0021f078(&G->head, G->items, G->count, 0x80);
    av1_fn_0021f030(av1_g_00441308 + 0x14, 0);
    av1_fn_0021f030(av1_g_00441308 + 0x20, 0);
    for (p = G->head; p != 0; p = *(s32 *)PS2_PTR(p)) {
        *(s32 *)PS2_PTR(p + 0x50) = 0;
    }
    G->f30 = 0.2f;
    G->f34 = 0.2f;
    G->f38 = 0.2f;
    G->f48 = 1.0f;
    G->f4c = 0;
}
