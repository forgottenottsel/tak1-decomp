#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern u8 av1_g_004371b0[];
extern u8 av1_g_00437228[];
extern s32 av1_fn_00252ac0(s32 a0);
extern void av1_fn_002528b0(void);
extern void av1_fn_00256e10(s32 a0);
extern void av1_fn_00257a18(s32 a0);
extern void av1_fn_003949b0(void);
extern void av1_fn_00394cb8(s32 a0);

static inline void setp(s32 p, s32 v) {
    if (!*(u8 *)PS2_PTR(p + 8)) *(s32 *)PS2_PTR(p + 4) = v;
}

static inline void push(u64 d, u64 r) {
    if (av1_g_00428ad0 == 0x20) av1_fn_003949b0();
    {
        s32 n = av1_g_00428ad0;
        s32 a = (n << 4) + av1_g_00428ad4;
        *(u64 *)PS2_PTR(a + 8) = r;
        *(u64 *)PS2_PTR(a) = d;
        av1_g_00428ad0 = n + 1;
    }
}

void func_00252698(s32 o) {
    s32 t;
    *(u8 *)PS2_PTR(o + 0x868) = 1;
    if (*(u8 *)PS2_PTR(o + 0x90)) {
        av1_fn_002528b0();
        *(u8 *)PS2_PTR(o + 0x869) = *(u8 *)PS2_PTR(o + 0x18);
        *(u8 *)PS2_PTR(o + 0x86a) = *(u8 *)PS2_PTR(o + 0x390);
        *(u8 *)PS2_PTR(o + 0x86b) = *(u8 *)PS2_PTR(o + 0x391);
    }
    av1_fn_00394cb8(0);
    av1_fn_00256e10(av1_fn_00252ac0(o));
    t = PS2_ADDR(av1_g_004371b0);
    *(u8 *)PS2_PTR(t + 0x74) = 0;
    setp(t + 0x6c, *(u8 *)PS2_PTR(o + 0x18));
    if (*(u8 *)PS2_PTR(o + 0x18)) {
        u8 *b;
        s32 c;
        s32 e;
        setp(t + 0x90, *(s32 *)PS2_PTR(o + 0x10));
        setp(t + 0x9c, *(s32 *)PS2_PTR(o + 0x14));
        b = (u8 *)PS2_PTR(o + 0x19);
        c = b[3] << 24 | b[2] << 16 | b[1] << 8 | b[0];
        e = t + 0x84;
        if (!*(u8 *)PS2_PTR(e + 8) && (*(s32 *)PS2_PTR(t + 0x84) != 0 || *(s32 *)PS2_PTR(e + 4) != c)) {
            u8 k[4];
            u8 g = c >> 8, bl = c >> 16;
            k[1] = g;
            *(s32 *)PS2_PTR(e + 4) = c;
            *(s32 *)PS2_PTR(t + 0x84) = 0;
            k[3] = (u32)c >> 24;
            k[0] = c;
            k[2] = bl;
            push(k[0] | k[1] << 8 | k[2] << 16, 0x3d);
        }
        setp(PS2_ADDR(av1_g_00437228), *(s32 *)PS2_PTR(o + 0x20));
        setp(PS2_ADDR(av1_g_00437228) + 0x30, *(s32 *)PS2_PTR(o + 0x24));
    } else {
        *(u8 *)PS2_PTR(t + 0x74) = 1;
    }
    if (*(u8 *)PS2_PTR(o + 0x84)) av1_fn_00257a18(o + 0x74);
    *(u8 *)PS2_PTR(o + 0x868) = 0;
}
