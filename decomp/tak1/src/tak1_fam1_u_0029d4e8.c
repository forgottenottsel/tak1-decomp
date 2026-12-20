#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_004412d0[];
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern s32 av1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0021f030(void *a0, s32 a1);
extern void av1_fn_0021f078(void *a0, s32 a1, s32 a2, s32 a3);

typedef struct {
    u8 pad0[0x18];
    s32 items;
    u8 pad1c[4];
    s32 count;
    u8 f24;
    u8 pad25;
    u16 f26;
    s32 f28;
    u8 pad2c[8];
} Mgr29D4E8;

#define G ((Mgr29D4E8 *)(void *)av1_g_004412d0)

s32 func_0029D4E8(s32 count) {
    s32 i;
    u8 *e;

    av1_fn_00380e38(G, 0, 0x34);
    G->f24 = 0;
    G->f26 = 0x9000;
    if (count == 0) {
        return 1;
    }
    G->count = count;
    G->items = av1_fn_0021ca78(count * 0x88, 0x10, 0);
    av1_fn_0021f030(G, 0x84);
    av1_fn_0021f078(G, G->items, G->count, 0x88);
    av1_fn_0021f030(av1_g_004412d0 + 0xc, 0x84);
    G->f28 = av1_fn_0021ca78(G->count << 2, 0x10, 0);
    e = (u8 *)PS2_PTR(G->items);
    for (i = 0; i < G->count; i++, e += 0x88) {
        e[0] = 2;
        e[1] = 0;
        *(u16 *)(e + 2) = 0;
        *(s32 *)(e + 4) = 0;
    }
    return 1;
}
