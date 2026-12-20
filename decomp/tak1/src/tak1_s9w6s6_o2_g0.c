#include "ps2_vu0_mmi.h"

extern char av1_s9w6s6_g_0042a030[];
extern char av1_s9w6s6_g_0042a038[];
extern char av1_s9w6s6_g_0042a040[];
extern char av1_s9w6s6_g_0042a050[];
extern char av1_s9w6s6_g_0042a058[];
extern char av1_s9w6s6_g_0042a068[];
extern char av1_s9w6s6_g_0042a078[];
extern char av1_s9w6s6_g_0042a088[];
extern char av1_s9w6s6_g_0042a090[];
extern char av1_s9w6s6_g_0042a0a0[];
extern char av1_s9w6s6_g_0042a0a8[];
extern char av1_s9w6s6_g_0042a0b0[];
extern f32 av1_s9w6s6_fn_0027b958(u8 *obj, s32 x, s32 y, f32 *out);
extern s32 av1_s9w6s6_fn_001044a8(u8 *a0, u8 *a1, s32 a2);
extern s32 av1_s9w6s6_fn_0021a6b0(s32);
extern s32 av1_s9w6s6_fn_0021a748(void);
extern s32 av1_s9w6s6_fn_00286bd8(u8 *, const char *, s32);
extern s32 av1_s9w6s6_fn_0033f6d8(const u8 *self);
extern s32 av1_s9w6s6_fn_00381438(const char *s);
extern u8 *av1_s9w6s6_fn_0010ff98(u8 *a0);
extern u8 *av1_s9w6s6_fn_0010fff8(u8 *, s32);
extern u8 *av1_s9w6s6_fn_002867a0(s32, s32, s32);
extern void av1_s9w6s6_fn_0021a708(s32 a0);
extern void av1_s9w6s6_fn_00286720(u8 *a0, s32 a1);
extern void av1_s9w6s6_fn_00286a30(u8 *obj);
extern void av1_s9w6s6_fn_00334750(u8 *, f32, f32);
extern void av1_s9w6s6_fn_00334980(u8 *self);
extern void av1_s9w6s6_fn_00334b98(u8 *p, s32 enable);
extern void av1_s9w6s6_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_s9w6s6_fn_00340f18(u8 *self);
extern void av1_s9w6s6_fn_00340fc8(u8 *self, s8 a1);

void av1_s9w6s6_001109c0(u8 *arg0) {
    s32 var_s1;
    u8 *temp_s0;
    u8 *temp_v1;
    u8 *var_s0;

    temp_s0 = arg0 + 0x10;
    var_s1 = av1_s9w6s6_fn_0033f6d8(temp_s0);
    var_s0 = av1_s9w6s6_fn_0010fff8(temp_s0, 0);
    if (var_s1 > 0) {
        do {
            if (*(u8 **)(var_s0 + 0xA30) == NULL) {
                av1_s9w6s6_fn_00340fc8(var_s0 + 0x8C0, 0);
            }
            if (var_s0 == av1_s9w6s6_fn_0010ff98(arg0 + 0x10)) {
                av1_s9w6s6_fn_00334750(*(u8 **)(var_s0 + 0xA30) + 0xF4, 0.0f, 1.0f);
                av1_s9w6s6_fn_00334750(*(u8 **)(var_s0 + 0xA30) + 0xF4, 0.2f, 1.3f);
                av1_s9w6s6_fn_00334b98(*(u8 **)(var_s0 + 0xA30) + 0xF4, 1);
                av1_s9w6s6_fn_00334bb8(*(u8 **)(var_s0 + 0xA30) + 0xF4, 0);
                av1_s9w6s6_fn_00334750(*(u8 **)(var_s0 + 0xA30) + 0x124, 0.0f, 1.0f);
                av1_s9w6s6_fn_00334750(*(u8 **)(var_s0 + 0xA30) + 0x124, 0.2f, 1.3f);
                av1_s9w6s6_fn_00334b98(*(u8 **)(var_s0 + 0xA30) + 0x124, 1);
                av1_s9w6s6_fn_00334bb8(*(u8 **)(var_s0 + 0xA30) + 0x124, 0);
            }
            var_s1 -= 1;
            av1_s9w6s6_fn_00334750(*(u8 **)(var_s0 + 0xA30) + 0x304, 0.0f, 1.0f);
            av1_s9w6s6_fn_00334750(*(u8 **)(var_s0 + 0xA30) + 0x304, 0.2f, 0.0f);
            av1_s9w6s6_fn_00334b98(*(u8 **)(var_s0 + 0xA30) + 0x304, 1);
            av1_s9w6s6_fn_00334bb8(*(u8 **)(var_s0 + 0xA30) + 0x304, 0);
            av1_s9w6s6_fn_00340fc8(var_s0 + 0x560, 0);
            av1_s9w6s6_fn_00334750(*(u8 **)(var_s0 + 0x6D0) + 0x304, 0.0f, 1.0f);
            av1_s9w6s6_fn_00334750(*(u8 **)(var_s0 + 0x6D0) + 0x304, 0.2f, 0.0f);
            av1_s9w6s6_fn_00334b98(*(u8 **)(var_s0 + 0x6D0) + 0x304, 1);
            av1_s9w6s6_fn_00334bb8(*(u8 **)(var_s0 + 0x6D0) + 0x304, 0);
            temp_v1 = *(u8 **)(var_s0 + 0x1A0);
            var_s0 = (*(u8 *(**)(u8 *))(temp_v1 + 0x324))(var_s0 + *(s16 *)(temp_v1 + 0x320));
        } while (var_s1 != 0);
    }
    av1_s9w6s6_fn_00340f18(arg0 + 0x1D0);
}
s32 av1_s9w6s6_001d2e08(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 temp_s3;
    u8 *temp_v1;

    temp_v1 = *(u8 **)(arg0 + 4);
    temp_s3 = (*(s32 (**)(u8 *))(temp_v1 + 0xCC))(arg0 + *(s16 *)(temp_v1 + 0xC8));
    if (arg2 != 0) {
        *(u8 *)(arg1 + 0) = *(u8 *)(arg0 + 0xF45);
        *(u8 *)(arg1 + 1) = *(u8 *)(arg0 + 0xF46);
        *(f32 *)(arg1 + 4) = *(f32 *)(arg0 + 0xF48);
        *(f32 *)(arg1 + 8) = *(f32 *)(arg0 + 0xF4C);
        *(u8 *)(arg1 + 0xC) = *(u8 *)(arg0 + 0xF50);
        *(u8 *)(arg1 + 0xD) = *(u8 *)(arg0 + 0xF58);
        *(s32 *)(arg1 + 0x14) = *(s32 *)(arg0 + 0xF80);
        *(f32 *)(arg1 + 0x18) = *(f32 *)(arg0 + 0xF84);
        *(f32 *)(arg1 + 0x1C) = *(f32 *)(arg0 + 0xF88);
        *(f32 *)(arg1 + 0x20) = *(f32 *)(arg0 + 0xF8C);
        *(f32 *)(arg1 + 0x24) = *(f32 *)(arg0 + 0xF9C);
        *(f32 *)(arg1 + 0x28) = *(f32 *)(arg0 + 0xFB8);
        *(f32 *)(arg1 + 0x2C) = *(f32 *)(arg0 + 0xFBC);
        *(f32 *)(arg1 + 0x30) = *(f32 *)(arg0 + 0xFD4);
        *(f32 *)(arg1 + 0x34) = *(f32 *)(arg0 + 0xFD8);
        *(f32 *)(arg1 + 0x38) = *(f32 *)(arg0 + 0xFE8);
        *(u8 *)(arg1 + 0x3C) = *(u8 *)(arg0 + 0xFEC);
        *(u8 *)(arg1 + 0x3D) = *(u8 *)(arg0 + 0xFED);
        *(f32 *)(arg1 + 0x40) = *(f32 *)(arg0 + 0xFFC);
        *(f32 *)(arg1 + 0x44) = *(f32 *)(arg0 + 0x100C);
        *(f32 *)(arg1 + 0x48) = *(f32 *)(arg0 + 0x1010);
        *(s32 *)(arg1 + 0x4C) = *(s32 *)(arg0 + 0x1038);
        *(f32 *)(arg1 + 0x50) = *(f32 *)(arg0 + 0x1040);
        *(f32 *)(arg1 + 0x54) = *(f32 *)(arg0 + 0x1044);
        *(ps2_s128 *)(arg1 + 0x60) = *(ps2_s128 *)(arg0 + 0x11F0);
        *(ps2_s128 *)(arg1 + 0x70) = *(ps2_s128 *)(arg0 + 0x1200);
        *(f32 *)(arg1 + 0x10) = *(f32 *)(arg0 + 0xF40);
    } else {
        *(u8 *)(arg0 + 0xF45) = *(u8 *)(arg1 + 0);
        *(u8 *)(arg0 + 0xF46) = *(u8 *)(arg1 + 1);
        *(f32 *)(arg0 + 0xF48) = *(f32 *)(arg1 + 4);
        *(f32 *)(arg0 + 0xF4C) = *(f32 *)(arg1 + 8);
        *(u8 *)(arg0 + 0xF50) = *(u8 *)(arg1 + 0xC);
        *(u8 *)(arg0 + 0xF58) = *(u8 *)(arg1 + 0xD);
        *(s32 *)(arg0 + 0xF80) = *(s32 *)(arg1 + 0x14);
        *(f32 *)(arg0 + 0xF84) = *(f32 *)(arg1 + 0x18);
        *(f32 *)(arg0 + 0xF88) = *(f32 *)(arg1 + 0x1C);
        *(f32 *)(arg0 + 0xF8C) = *(f32 *)(arg1 + 0x20);
        *(f32 *)(arg0 + 0xF9C) = *(f32 *)(arg1 + 0x24);
        *(f32 *)(arg0 + 0xFB8) = *(f32 *)(arg1 + 0x28);
        *(f32 *)(arg0 + 0xFBC) = *(f32 *)(arg1 + 0x2C);
        *(f32 *)(arg0 + 0xFD4) = *(f32 *)(arg1 + 0x30);
        *(f32 *)(arg0 + 0xFD8) = *(f32 *)(arg1 + 0x34);
        *(f32 *)(arg0 + 0xFE8) = *(f32 *)(arg1 + 0x38);
        *(u8 *)(arg0 + 0xFEC) = *(u8 *)(arg1 + 0x3C);
        *(u8 *)(arg0 + 0xFED) = *(u8 *)(arg1 + 0x3D);
        *(f32 *)(arg0 + 0xFFC) = *(f32 *)(arg1 + 0x40);
        *(f32 *)(arg0 + 0x100C) = *(f32 *)(arg1 + 0x44);
        *(f32 *)(arg0 + 0x1010) = *(f32 *)(arg1 + 0x48);
        *(s32 *)(arg0 + 0x1038) = *(s32 *)(arg1 + 0x4C);
        *(f32 *)(arg0 + 0x1040) = *(f32 *)(arg1 + 0x50);
        *(f32 *)(arg0 + 0x1044) = *(f32 *)(arg1 + 0x54);
        *(ps2_s128 *)(arg0 + 0x11F0) = *(ps2_s128 *)(arg1 + 0x60);
        *(ps2_s128 *)(arg0 + 0x1200) = *(ps2_s128 *)(arg1 + 0x70);
        *(f32 *)(arg0 + 0xF40) = *(f32 *)(arg1 + 0x10);
    }
    av1_s9w6s6_fn_001044a8(arg0 + 0x1050, arg1 + 0x80, arg2);
    return temp_s3;
}
void av1_s9w6s6_0027b9e0(u8 *arg0, f32 fparg0) {
    f32 sp0;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    s32 x;
    s32 y;
    s32 idx;

    idx = 0;
    for (y = 0; y < *(s32 *)(arg0 + 0x174); y++) {
        for (x = 0; x < *(s32 *)(arg0 + 0x174); x++) {
            sp0 = 0.0f;
            f0 = av1_s9w6s6_fn_0027b958(arg0, x - 2, y, &sp0);
            f1 = av1_s9w6s6_fn_0027b958(arg0, x, y - 2, &sp0);
            f2 = av1_s9w6s6_fn_0027b958(arg0, x + 2, y, &sp0);
            f3 = av1_s9w6s6_fn_0027b958(arg0, x, y + 2, &sp0);
            f4 = av1_s9w6s6_fn_0027b958(arg0, x - 1, y, &sp0);
            f5 = av1_s9w6s6_fn_0027b958(arg0, x, y - 1, &sp0);
            f6 = av1_s9w6s6_fn_0027b958(arg0, x + 1, y, &sp0);
            ((f32 *)(*(u8 **)(arg0 + 0x190)))[idx] += (f0 + f1 + f2 + f3 + f4 + f5 + f6 + av1_s9w6s6_fn_0027b958(arg0, x, y + 1, &sp0)) - sp0 * ((f32 *)(*(u8 **)(arg0 + 0x18C)))[idx];
            ((f32 *)(*(u8 **)(arg0 + 0x190)))[idx] *= *(f32 *)(arg0 + 0x19C);
            ((f32 *)(*(u8 **)(arg0 + 0x194)))[idx] = ((f32 *)(*(u8 **)(arg0 + 0x190)))[idx] * fparg0;
            idx++;
        }
    }
    idx = 0;
    for (y = 0; y < *(s32 *)(arg0 + 0x174); y++) {
        for (x = 0; x < *(s32 *)(arg0 + 0x174); x++) {
            ((f32 *)(*(u8 **)(arg0 + 0x18C)))[idx] += ((f32 *)(*(u8 **)(arg0 + 0x198)))[idx] * ((f32 *)(*(u8 **)(arg0 + 0x190)))[idx] * fparg0;
            idx++;
        }
    }
}
void av1_s9w6s6_002c6828(u8 *arg0, s32 arg1) {
    char *sp0;
    char *sp4;
    s32 temp_s0;
    s32 temp_s1;
    s32 var_s3;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *var_s0;

    temp_s0 = av1_s9w6s6_fn_0021a6b0(arg1);
    temp_s1 = av1_s9w6s6_fn_0021a748();
    av1_s9w6s6_fn_0021a708(0);
    *(u8 **)(arg0 + 0xC) = av1_s9w6s6_fn_002867a0(temp_s0, 1, 1);
    av1_s9w6s6_fn_0021a708(temp_s1);
    temp_a0 = *(u8 **)(arg0 + 0xC);
    if (temp_a0 != NULL) {
        av1_s9w6s6_fn_00286bd8(temp_a0, av1_s9w6s6_g_0042a030, 2);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a038, 5);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a040, 0xB);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a050, 4);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a058, 0xC);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a068, 8);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a078, 8);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a088, 6);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a090, 0xA);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a030, 2);
        av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a0a0, 1);
        for (var_s3 = 0; var_s3 < *(s32 *)(arg0 + 0); var_s3++) {
            if ((*(s32 (**)(u8 *, s32, char **, char **))(*(u8 **)(arg0 + 0x10) + 0x34))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x10) + 0x30), var_s3, &sp0, &sp4) != 0) {
                av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a0a8, 1);
                av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), sp0, av1_s9w6s6_fn_00381438(sp0));
                av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a0b0, 1);
                av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), sp4, av1_s9w6s6_fn_00381438(sp4));
                av1_s9w6s6_fn_00286bd8(*(u8 **)(arg0 + 0xC), av1_s9w6s6_g_0042a0a0, 1);
                var_s0 = *(u8 **)(arg0 + 4);
                while (var_s0 != NULL) {
                    u8 *vt = *(u8 **)(var_s0 + 8);
                    (*(void (**)(u8 *, s32))(vt + 0x24))(var_s0 + *(s16 *)(vt + 0x20), var_s3);
                    var_s0 = *(u8 **)(var_s0 + 4);
                }
            }
        }
        av1_s9w6s6_fn_00286a30(*(u8 **)(arg0 + 0xC));
        temp_a0_2 = *(u8 **)(arg0 + 0xC);
        if (temp_a0_2 != NULL) {
            av1_s9w6s6_fn_00286720(temp_a0_2, 3);
        }
        *(u8 **)(arg0 + 0xC) = NULL;
    }
}
void av1_s9w6s6_0033f238(u8 *arg0) {
    s32 i;

    av1_s9w6s6_fn_00334980(arg0);
    av1_s9w6s6_fn_00334980(arg0 + 0x34);
    av1_s9w6s6_fn_00334980(arg0 + 0x64);
    av1_s9w6s6_fn_00334980(arg0 + 0x94);
    av1_s9w6s6_fn_00334980(arg0 + 0xC4);
    av1_s9w6s6_fn_00334980(arg0 + 0xF4);
    av1_s9w6s6_fn_00334980(arg0 + 0x124);
    av1_s9w6s6_fn_00334980(arg0 + 0x244);
    av1_s9w6s6_fn_00334980(arg0 + 0x274);
    av1_s9w6s6_fn_00334980(arg0 + 0x2A4);
    av1_s9w6s6_fn_00334980(arg0 + 0x2D4);
    av1_s9w6s6_fn_00334980(arg0 + 0x304);
    av1_s9w6s6_fn_00334980(arg0 + 0x334);
    av1_s9w6s6_fn_00334980(arg0 + 0x364);
    av1_s9w6s6_fn_00334980(arg0 + 0x394);
    av1_s9w6s6_fn_00334980(arg0 + 0x214);
    av1_s9w6s6_fn_00334980(arg0 + 0x154);
    av1_s9w6s6_fn_00334980(arg0 + 0x184);
    av1_s9w6s6_fn_00334980(arg0 + 0x1B4);
    av1_s9w6s6_fn_00334980(arg0 + 0x1E4);
    for (i = 0; i < 4; i++) {
        av1_s9w6s6_fn_00334980(arg0 + 0x3C4 + i * 0x180);
        av1_s9w6s6_fn_00334980(arg0 + 0x3F4 + i * 0x180);
        av1_s9w6s6_fn_00334980(arg0 + 0x424 + i * 0x180);
        av1_s9w6s6_fn_00334980(arg0 + 0x454 + i * 0x180);
        av1_s9w6s6_fn_00334980(arg0 + 0x484 + i * 0x180);
        av1_s9w6s6_fn_00334980(arg0 + 0x4B4 + i * 0x180);
        av1_s9w6s6_fn_00334980(arg0 + 0x4E4 + i * 0x180);
        av1_s9w6s6_fn_00334980(arg0 + 0x514 + i * 0x180);
        av1_s9w6s6_fn_00334980(arg0 + 0x9C4 + i * 0x60);
        av1_s9w6s6_fn_00334980(arg0 + 0x9F4 + i * 0x60);
    }
}
