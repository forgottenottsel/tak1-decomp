#include "ps2_types.h"

extern f32 av1_s9w7s4_fn_0037cdc8(f32 f12, f32 f13);
extern u8 *av1_s9w7s4_fn_0018dfb0(u8 *a0, u8 *a1, u8 *a2, u8 *a3, f32 f12, s32 a4);
extern u8 av1_s9w7s4_g_003fc598[];
extern u8 av1_s9w7s4_g_003fc5b8[];
extern u8 av1_s9w7s4_g_003fc5d0[];
extern u8 av1_s9w7s4_g_003fc5e8[];
extern u8 av1_s9w7s4_g_00422470[];
extern u8 av1_s9w7s4_g_004229d8[];
extern u8 av1_s9w7s4_g_00426058[];
extern void av1_s9w7s4_fn_00187c50(u8 *self);
extern void av1_s9w7s4_fn_002881e0(u8 *a0, u8 *a1, s32 a2);
extern void av1_s9w7s4_fn_002a2f48(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 f0, f32 f1, f32 f2, f32 f3, s32 a6, s32 a7, s32 a8);
extern void av1_s9w7s4_fn_002be3e0(u8 *a0, s32 a1, u8 *a2, f32 f0);
extern void av1_s9w7s4_fn_002fece0(u8 *a0);
extern void av1_s9w7s4_fn_00380c84(u32 a0, u32 a1, u32 a2);

void av1_s9w7s4_001c78a0(void *arg0, u8 *arg1) {
    u8 *obj;
    u8 *vt;
    u8 *pos;
    u8 *sub;

    (void)arg0;
    switch (*(s32 *)(arg1 + 0x268)) {
    case 0x10:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
        sub = arg1 + 0x50;
        pos = arg1 + 0x40;
        obj = av1_s9w7s4_fn_0018dfb0(
            av1_s9w7s4_g_00422470,
            av1_s9w7s4_g_00422470,
            av1_s9w7s4_g_003fc598,
            pos,
            av1_s9w7s4_fn_0037cdc8(*(f32 *)(sub + 0x18), *(f32 *)(sub + 0x20)),
            *(s32 *)(arg1 + 0x498));
        *(u16 *)(*(u8 **)(obj + 0xA4) + 0x9A) = *(u16 *)(*(u8 **)(arg1 + 0xA4) + 0x9A);
        av1_s9w7s4_fn_002fece0(*(u8 **)(obj + 0xA4));
        vt = *(u8 **)(obj + 0x30);
        ((void (*)(u8 *))(size_t)(*(u32 *)(vt + 0x174)))(obj + *(s16 *)(vt + 0x170));
        av1_s9w7s4_fn_002881e0(av1_s9w7s4_g_004229d8, obj, 0);
        av1_s9w7s4_fn_002881e0(av1_s9w7s4_g_00426058, obj, 0);
        if (*(s32 *)(arg1 + 0x268) == 0x25) {
            av1_s9w7s4_fn_002a2f48(av1_s9w7s4_g_003fc5b8, pos, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
        } else {
            av1_s9w7s4_fn_002a2f48(av1_s9w7s4_g_003fc5d0, pos, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
        }
        av1_s9w7s4_fn_00187c50(arg1);
        av1_s9w7s4_fn_002be3e0(*(u8 **)(obj + 0xA4), 3, av1_s9w7s4_g_003fc5e8, 10.0f);
        break;
    default:
        break;
    }
}
s32 av1_s9w7s4_002cb8a8(u8 *arg0, u8 *arg1, s32 arg2) {
    u32 n;
    u32 q;
    u32 p;
    u32 r;

    q = *(u32 *)(arg1 + 0xC);
    p = *(u32 *)(arg0 + 0x30);
    r = *(u32 *)(arg0 + 0x34);
    n = (u32)(r >= p ? r - p : *(u32 *)(arg0 + 0x2C) - p);
    if (n > *(u32 *)(arg1 + 0x10)) {
        n = *(u32 *)(arg1 + 0x10);
    }
    if (n != 0 && arg2 == -5) {
        arg2 = 0;
    }
    *(u32 *)(arg1 + 0x10) -= n;
    *(u32 *)(arg1 + 0x14) += n;
    if (*(u32 *)(arg0 + 0x38) != 0) {
        u32 check = ((u32 (*)(u32, u32, u32))(size_t)(*(u32 *)(arg0 + 0x38)))(*(u32 *)(arg0 + 0x3C), p, n);
        *(u32 *)(arg0 + 0x3C) = check;
        *(u32 *)(arg1 + 0x30) = check;
    }
    av1_s9w7s4_fn_00380c84(q, p, n);
    q += n;
    p += n;
    if (p == *(u32 *)(arg0 + 0x2C)) {
        p = *(u32 *)(arg0 + 0x28);
        if (*(u32 *)(arg0 + 0x34) == *(u32 *)(arg0 + 0x2C)) {
            *(u32 *)(arg0 + 0x34) = p;
        }
        n = *(u32 *)(arg0 + 0x34) - p;
        if (n > *(u32 *)(arg1 + 0x10)) {
            n = *(u32 *)(arg1 + 0x10);
        }
        if (n != 0 && arg2 == -5) {
            arg2 = 0;
        }
        *(u32 *)(arg1 + 0x10) -= n;
        *(u32 *)(arg1 + 0x14) += n;
        if (*(u32 *)(arg0 + 0x38) != 0) {
            u32 check = ((u32 (*)(u32, u32, u32))(size_t)(*(u32 *)(arg0 + 0x38)))(*(u32 *)(arg0 + 0x3C), p, n);
            *(u32 *)(arg0 + 0x3C) = check;
            *(u32 *)(arg1 + 0x30) = check;
        }
        av1_s9w7s4_fn_00380c84(q, p, n);
        q += n;
        p += n;
    }
    *(u32 *)(arg1 + 0xC) = q;
    *(u32 *)(arg0 + 0x30) = p;
    return arg2;
}
