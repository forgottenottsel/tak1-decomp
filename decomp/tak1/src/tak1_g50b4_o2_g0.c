#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern s32 av1_fn_001c19a0(u8 *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern u8 av1_g_00426310[];
extern void av1_fn_001b9458(u8 *p, u8 *v);
extern void av1_fn_001be1d8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern void av1_fn_001f4060(u8 *self, void *a1);
extern void av1_fn_001f40b0(u8 *self, void *a1);

void av1_g50_001dc4e8(u8 **a0) {
    u8 flag;
    u8 *p;
    u8 *sub;
    u8 *vt;
    *((u8 *)a0 + 0xfc) = 0;
    av1_fn_001f4060((u8 *)a0[0x9c / 4] + 0xe8, (u8 *)a0[0x9c / 4] + 0xf0);
    av1_fn_001f40b0((u8 *)a0[0x9c / 4] + 0xe8, (u8 *)a0[0x9c / 4] + 0x2a0);
    a0[0xf8 / 4] = 0;
    *(f32 *)((u8 *)a0 + 0xe8) = *(f32 *)((u8 *)a0 + 0xe4) = *(f32 *)((u8 *)a0 + 0xe0);
    a0[0x18 / 4] = (u8 *)a0 + 0xc8;
    av1_fn_001b9458(a0[0], (u8 *)a0 + 8);
    av1_fn_001be1d8(a0[0], av1_g_00426310, 1, 0);
    av1_fn_001c19a0(a0[0], 0x100, 1, 1, 0, 1);
    flag = 1;
    p = a0[0];
    sub = *(u8 **)(p + 0x414);
    vt = *(u8 **)(sub + 4);
    (*(void (**)(u8 *, u8 *))(vt + 0xc))(sub + *(s16 *)(vt + 8), &flag);
}
void av1_g50_002c3768(u32 *a0, u32 *a1, u32 a2) {
    if (a1[4] == 0) {
        u32 mask = a0[2];
        u32 *head;
        u32 diff;
        a1[4] = OPENTAK_P2I(u32, a0);
        a2 &= mask;
        a1[5] = a2;
        head = OPENTAK_I2P(u32 *, a0[0]);
        if (head == 0) {
            a1[1] = 0;
            a1[0] = 0;
        } else {
            a1[1] = OPENTAK_P2I(u32, head);
            a1[0] = 0;
            head[0] = OPENTAK_P2I(u32, a1);
        }
        a0[0] = OPENTAK_P2I(u32, a1);
        a0[7] = ~a2 & a0[7];
        diff = a0[6] ^ (a0[6] | a2);
        if (diff != 0) {
            u32 bit = 1;
            s32 i = 0;
            u32 *p = a0 + 8;
            do {
                if ((diff & bit) != 0) {
                    a0[7] |= bit;
                    *p = OPENTAK_P2I(u32, a1);
                    if (i < (s32)a0[4]) {
                        a0[3] = bit;
                        a0[4] = (u32)i;
                    }
                    if ((s32)a0[5] < i) {
                        a0[5] = (u32)i;
                    }
                }
                i++;
                p++;
                bit <<= 1;
            } while (i < 0x20);
        }
        a0[6] |= a2;
    }
}
