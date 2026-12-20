#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_0042ad84;
extern void av1_fn_002aceb0(void);
extern s32 av1_gp_0042ad84;
extern u32 av1_fn_00143740(s32 a0, s32 a1);
extern s32 av1_fn_002b8c70(s32 a0);
extern s32 av1_fn_001422c8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_fn_00143088(s32 a0, s32 a1);
extern u32 av1_fn_001438e0(s32 a0, s32 a1);
extern u8 av1_g_003f3478[];
extern s32 av1_g_004283ac;
extern void av1_fn_0022a6e0(s32 a0, const char *fmt, ...);
typedef struct { u8 v; } B1;
static __inline__ s32 le0(s32 v) { return v < 1; }
static __inline__ u8 dead(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xad) != 0) r.v = le0(*(s32 *)PS2_PTR(p + 0xb0));
    return r.v;
}

void func_001420B0(s32 a0, s32 a1, s32 a2) {
    s32 n;
    s32 g;
    s32 o;
    u32 k;
    s32 nf = 0;
    s32 ns = 0;
    s32 h = h;
    n = *(s32 *)PS2_PTR(av1_g_0042ad84 + 0x14);
    for (; n;) {
        av1_fn_002aceb0();
        o = *(s32 *)PS2_PTR(n);
        if (dead(o)) goto next;
        k = av1_fn_00143740(a0, o);
        switch (k) {
        case 0:
            if (av1_fn_002b8c70(*(s32 *)PS2_PTR(o + 0xa4)) != 0) {
                h = av1_fn_001422c8(a0, h, o, a2, k, 1);
                ns++;
                *(s32 *)PS2_PTR(a2 + 0xc) = *(s32 *)PS2_PTR(o + 0x654);
                a2 = h;
            }
            if (av1_fn_00143088(a0, o) != 0) {
                nf++;
                *(s32 *)PS2_PTR(a1 + 0x10) = *(s32 *)PS2_PTR(o + 0x160);
                *(ps2_u128 *)PS2_PTR(a1) = *(ps2_u128 *)PS2_PTR(o + 0x40);
                *(s32 *)PS2_PTR(a1 + 0x14) = *(s32 *)PS2_PTR(o + 0x654);
                *(ps2_u128 *)PS2_PTR(a1 + 0x20) = *(ps2_u128 *)PS2_PTR(o + 0x2f0);
                *(s32 *)PS2_PTR(a1 + 0x30) = *(s32 *)PS2_PTR(o + 0x684);
                *(u8 *)PS2_PTR(a1 + 0x38) = av1_fn_001438e0(a0, o);
                *(s32 *)PS2_PTR(a1 + 0x34) = *(s32 *)PS2_PTR(o + 0x498);
                a1 += 0x40;
                if (*(u8 *)PS2_PTR(a0 + 0x49) == 0)
                    av1_fn_0022a6e0(av1_g_004283ac, (const char *)av1_g_003f3478, o + 0x224,
                                    *(s32 *)PS2_PTR(o + 0xa4) + 0xd0, *(s32 *)PS2_PTR(o + 0x160));
            }
            break;
        case 3:
            {
                u32 t = *(u32 *)PS2_PTR(o + 0x268);
                *(u32 *)PS2_PTR(a2 + 0xc) = t;
                if (t == 0xffffffffU) break;
            }
            goto add;
        case 1:
        case 2:
        add:
            h = av1_fn_001422c8(a0, h, o, a2, k, 1);
            ns++;
            a2 = h;
            break;
        }
    next:
        g = av1_gp_0042ad84;
        if (n) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(g + 0x14);
    }
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x20) + 0x2c) = nf;
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x20) + 0x30) = ns;
}
