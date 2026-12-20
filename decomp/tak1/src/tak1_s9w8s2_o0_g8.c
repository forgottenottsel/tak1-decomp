#include "ps2_types.h"

extern s32 av1_s9w8s2_g_003e7470[];
extern s32 av1_s9w8s2_g_003e7a88[];
extern s32 av1_s9w8s2_g_0042bd84[];
extern s32 av1_s9w8s2_g_0042cf74[];
extern s32 av1_s9w8s2_g_0042cf78[];
extern s32 av1_s9w8s2_g_0042cf7c[];
extern s32 av1_s9w8s2_g_0042cf80[];
extern s32 av1_s9w8s2_g_0042cf84[];
extern s32 av1_s9w8s2_g_0044ca80[];
extern s32 av1_s9w8s2_g_0044d600[];
extern s32 av1_s9w8s2_g_0044d6c0[];
extern s32 av1_s9w8s2_g_0044d8d0[];
extern s32 av1_s9w8s2_g_0044d990[];
extern s32 av1_s9w8s2_g_0044d9b8[];
extern s32 av1_s9w8s2_g_0044d9e0[];
extern s32 av1_s9w8s2_g_0044da08[];
extern s32 av1_s9w8s2_g_0044da30[];
extern s32 av1_s9w8s2_g_0044daf0[];
extern s32 av1_s9w8s2_g_0044dbb0[];
extern s32 av1_s9w8s2_g_0044dc70[];
extern s32 av1_s9w8s2_gp_0042bd4c;
extern s32 av1_s9w8s2_gp_0042bd68;
extern s32 av1_s9w8s2_gp_0042bd80;
extern s32 av1_s9w8s2_gp_0042bd90;
extern s32 av1_s9w8s2_gp_0042bd94;
extern s32 av1_s9w8s2_gp_0042bd98;
extern s32 av1_s9w8s2_gp_0042bd9c;
extern s32 av1_s9w8s2_gp_0042bda0;
extern s32 av1_s9w8s2_gp_0042bda4;
extern s32 av1_s9w8s2_gp_0042bda8;
extern s32 av1_s9w8s2_gp_0042bdac;
extern s32 av1_s9w8s2_gp_0042bdb0;
extern s32 av1_s9w8s2_gp_0042bdb4;
extern s32 av1_s9w8s2_gp_0042bdbc;
extern s32 av1_s9w8s2_gp_0042bdc0;
extern s32 av1_s9w8s2_gp_0042bdec;
extern s32 av1_s9w8s2_gp_0042bdf0;
extern s32 av1_s9w8s2_gp_0042bdf4;
extern s32 av1_s9w8s2_gp_0042bdf8;
extern s32 av1_s9w8s2_gp_0042bdfc;
extern s32 av1_s9w8s2_gp_0042be00;
extern s32 av1_s9w8s2_gp_0042be0c;
extern s32 av1_s9w8s2_gp_0042be10;
extern s32 av1_s9w8s2_gp_0042be14;
extern s32 av1_s9w8s2_gp_0042be18;
extern s32 av1_s9w8s2_gp_0042be1c;
extern s32 av1_s9w8s2_gp_0042be20;
extern s32 av1_s9w8s2_gp_0042be24;
extern s32 av1_s9w8s2_gp_0042be28;
extern s32 av1_s9w8s2_gp_0042be34;
extern s32 av1_s9w8s2_gp_0042be98;
extern s32 av1_s9w8s2_gp_0042be9c;
extern s8 av1_s9w8s2_g_003e78d8[];
extern s8 av1_s9w8s2_g_0044d780[];
extern s8 av1_s9w8s2_g_0044d7b0[];
extern u16 av1_s9w8s2_g_003e7490[];
extern u16 av1_s9w8s2_g_003e74f0[];
extern u16 av1_s9w8s2_g_0044d870[];
extern u8 av1_s9w8s2_g_0044d7e0[];
extern u8 av1_s9w8s2_g_0044d810[];
extern u8 av1_s9w8s2_g_0044d840[];
extern u8 av1_s9w8s2_gp_0042bdb8;
extern u8 av1_s9w8s2_gp_0042bde8;
extern u8 av1_s9w8s2_gp_0042bde9;
extern u8 av1_s9w8s2_gp_0042bdea;
extern u8 av1_s9w8s2_gp_0042be38;
extern u8 av1_s9w8s2_gp_0042be39;
extern u8 av1_s9w8s2_gp_0042be3a;

extern u8 av1_s9w8s2_g_003e78a8[3][16];
extern s32 av1_s9w8s2_g_0044d280[][3];
extern s32 av1_s9w8s2_g_0044d284[][3];
extern s32 av1_s9w8s2_g_0044d288[][3];

void av1_s9w8s2_0035c6e0(void) {
    s32 i;
    s32 v4;
    s32 v8;
    s32 vc;
    u8 v10;
    s32 v14;
    u8 v18;
    s32 v1c;

    av1_s9w8s2_gp_0042bd68 = 0;
    if (av1_s9w8s2_gp_0042be98 == 2) {
        av1_s9w8s2_gp_0042be98 = 0;
        av1_s9w8s2_gp_0042be9c = 0;
    }
    av1_s9w8s2_gp_0042bda4 = 0;
    v14 = av1_s9w8s2_g_0044ca80[0];
    v1c = v14 * 9;
    av1_s9w8s2_gp_0042bdb0 = av1_s9w8s2_g_0044ca80[v1c + 1];
    if (av1_s9w8s2_gp_0042bdb0 == av1_s9w8s2_gp_0042be34) {
        return;
    }
    av1_s9w8s2_gp_0042be34 = av1_s9w8s2_gp_0042bdb0;

    for (i = 0; i < 0x30; i++) {
        if ((av1_s9w8s2_g_0044d780[i] == 1) || (av1_s9w8s2_g_0044d780[i] == 5)) {
            av1_s9w8s2_g_0044d780[i] = 0;
        } else if (av1_s9w8s2_g_0044d780[i] == 2) {
            av1_s9w8s2_g_0044d780[i] = 5;
        }
        av1_s9w8s2_g_003e78d8[i] = -1;
    }

    v1c = 0;
    for (i = 0; i < v14; i++) {
        v4 = av1_s9w8s2_g_0044ca80[v1c + 1];
        v18 = (u8)((v4 >> 4) & 0x3F);
        if (av1_s9w8s2_g_0044d780[v18] != 3) {
            av1_s9w8s2_g_0044d780[v18] = 1;
        } else {
            av1_s9w8s2_g_0044d780[v18] = 4;
        }
        v10 = (u8)((v4 >> 0xA) & 0x3F);
        av1_s9w8s2_g_0044d840[v18] = (u8)((v4 >> 2) & 3);
        if ((v4 & 3) != 0) {
            av1_s9w8s2_gp_0042bda4 = v4 & 3;
            av1_s9w8s2_gp_0042bda8 = v18;
        }
        av1_s9w8s2_g_0044d870[v18] = (u16)((v4 >> 0x10) & 0xFFFF);
        av1_s9w8s2_g_0044d8d0[v18] = av1_s9w8s2_g_0044ca80[v1c + 2] & 0xFFFFFF;
        av1_s9w8s2_g_0044d600[v18] = av1_s9w8s2_g_0044ca80[v1c + 3];
        av1_s9w8s2_g_0044d7b0[v18] = (s8)av1_s9w8s2_g_0044ca80[v1c + 4];
        av1_s9w8s2_g_0044d810[v18] = (u8)(((u32)av1_s9w8s2_g_0044ca80[v1c + 4] >> 0x1F) & 1);
        if (av1_s9w8s2_g_0044d7b0[v18] == 0) {
            av1_s9w8s2_g_003e78d8[av1_s9w8s2_g_0044d7e0[v18]] = (s8)v18;
        }
        av1_s9w8s2_g_0044d7e0[v18] = v10;
        av1_s9w8s2_g_0044daf0[v18] = av1_s9w8s2_g_0044ca80[v1c + 5];
        av1_s9w8s2_g_0044dbb0[v18] = av1_s9w8s2_g_0044ca80[v1c + 6];
        if (av1_s9w8s2_g_0044d780[v18] == 1) {
            av1_s9w8s2_g_0044dc70[v18] = av1_s9w8s2_g_0044ca80[v1c + 7];
        } else {
            av1_s9w8s2_g_0044dc70[v18] = 0;
        }
        v8 = (s16)av1_s9w8s2_g_0044ca80[v1c + 8];
        av1_s9w8s2_g_003e7490[v18] = (u16)(v8 & 0xFFFF);
        v8 = av1_s9w8s2_g_0044ca80[v1c + 8];
        v8 = v8 >> 0x10;
        v8 = v8 & 0xFFFF;
        if ((av1_s9w8s2_g_003e74f0[v18] & 0x8000) == 0) {
            av1_s9w8s2_g_003e74f0[v18] = (u16)v8;
        } else {
            av1_s9w8s2_g_003e74f0[v18] &= 0x7FFF;
        }
        av1_s9w8s2_g_0044d6c0[v18] = av1_s9w8s2_g_0044ca80[v1c + 9];
        v1c += 9;
    }

    i = 0;
    while (i < 0x30) {
        if (av1_s9w8s2_g_0044d780[i] == 4) {
            av1_s9w8s2_g_0044d780[i] = 3;
        } else if (av1_s9w8s2_g_0044d780[i] == 3) {
            av1_s9w8s2_g_0044d780[i] = 0;
        }
        i++;
    }

    av1_s9w8s2_gp_0042bdac = av1_s9w8s2_g_0044ca80[v1c + 2];
    av1_s9w8s2_gp_0042bd94 = av1_s9w8s2_g_0044ca80[v1c + 3];
    if (av1_s9w8s2_gp_0042be38 == 0) {
        av1_s9w8s2_gp_0042bd98 = av1_s9w8s2_g_0044ca80[v1c + 4];
    } else {
        av1_s9w8s2_gp_0042be38 = 0;
    }
    av1_s9w8s2_gp_0042bd90 = av1_s9w8s2_g_0044ca80[v1c + 5];

    for (i = 0; i < 3; i++) {
        for (v8 = 0; v8 < 16; v8++) {
            vc = av1_s9w8s2_g_0044ca80[v1c + 6 + i];
            vc = vc >> (30 - (v8 * 2));
            vc = vc & 3;
            if ((vc == 0) && (av1_s9w8s2_g_003e78a8[i][v8] == 3)) {
                av1_s9w8s2_g_003e78a8[i][v8] = 4;
            } else if ((vc == 0) && (av1_s9w8s2_g_003e78a8[i][v8] == 4)) {
                av1_s9w8s2_g_003e78a8[i][v8] = 0;
            } else {
                av1_s9w8s2_g_003e78a8[i][v8] = (u8)vc;
            }
        }
    }

    av1_s9w8s2_gp_0042bdbc = av1_s9w8s2_g_0044ca80[v1c + 9];
    av1_s9w8s2_g_0042cf74[0] = av1_s9w8s2_g_0044ca80[v1c + 10];
    av1_s9w8s2_gp_0042bdc0 = av1_s9w8s2_g_0044ca80[v1c + 11];
    v4 = v1c + 12;

    for (i = 0; i < 9; i++) {
        av1_s9w8s2_g_0044d990[i] = av1_s9w8s2_g_0044ca80[v4 + i];
        av1_s9w8s2_g_0044d9b8[i] = av1_s9w8s2_g_0044ca80[(v4 + i) + 9];
        av1_s9w8s2_g_0044da08[i] = av1_s9w8s2_g_0044ca80[(v4 + i) + 18];
        av1_s9w8s2_g_0044d9e0[i] = av1_s9w8s2_g_0044ca80[(v4 + i) + 27];
    }

    v4 += 36;
    av1_s9w8s2_g_0042cf78[0] = av1_s9w8s2_g_0044ca80[v4];
    av1_s9w8s2_g_0042cf7c[0] = av1_s9w8s2_g_0044ca80[v4 + 1];
    av1_s9w8s2_gp_0042bdfc = av1_s9w8s2_g_0044ca80[v4 + 2];
    av1_s9w8s2_gp_0042bdf8 = av1_s9w8s2_g_0044ca80[v4 + 3] >> 8;
    av1_s9w8s2_gp_0042bdf4 = av1_s9w8s2_g_0044ca80[v4 + 3] & 0xFF;
    av1_s9w8s2_gp_0042bdf0 = av1_s9w8s2_g_0044ca80[v4 + 4];
    av1_s9w8s2_gp_0042bdec = av1_s9w8s2_g_0044ca80[v4 + 5];
    av1_s9w8s2_g_0042cf80[0] = av1_s9w8s2_g_0044ca80[v4 + 6];
    av1_s9w8s2_g_0042cf84[0] = av1_s9w8s2_g_0044ca80[v4 + 7];
    if (av1_s9w8s2_gp_0042be39 == 0) {
        av1_s9w8s2_gp_0042bda0 = av1_s9w8s2_g_0044ca80[v4 + 8];
    } else {
        av1_s9w8s2_gp_0042be39 = 0;
    }
    if (av1_s9w8s2_gp_0042be3a == 0) {
        av1_s9w8s2_gp_0042bd9c = av1_s9w8s2_g_0044ca80[v4 + 9];
    } else {
        av1_s9w8s2_gp_0042be3a = 0;
    }
    av1_s9w8s2_gp_0042bde8 = (u8)(av1_s9w8s2_g_0044ca80[v4 + 10] & 1);
    av1_s9w8s2_gp_0042bde9 = (u8)(((u32)av1_s9w8s2_g_0044ca80[v4 + 10] >> 1) & 1);
    av1_s9w8s2_gp_0042bdea = (u8)(((u32)av1_s9w8s2_g_0044ca80[v4 + 10] >> 2) & 1);
    av1_s9w8s2_gp_0042be00 = av1_s9w8s2_g_0044ca80[v4 + 11];
    av1_s9w8s2_gp_0042be14 = av1_s9w8s2_g_0044ca80[v4 + 12];
    av1_s9w8s2_gp_0042be0c = av1_s9w8s2_g_0044ca80[v4 + 13];
    av1_s9w8s2_gp_0042be10 = av1_s9w8s2_g_0044ca80[v4 + 14];
    av1_s9w8s2_gp_0042be18 = av1_s9w8s2_g_0044ca80[v4 + 15];
    av1_s9w8s2_gp_0042be1c = av1_s9w8s2_g_0044ca80[v4 + 16];
    av1_s9w8s2_gp_0042be20 = av1_s9w8s2_g_0044ca80[v4 + 17];
    av1_s9w8s2_gp_0042be24 = av1_s9w8s2_g_0044ca80[v4 + 18];
    v8 = av1_s9w8s2_g_0044ca80[v4 + 19];

    for (i = 0; i < v8; i++) {
        av1_s9w8s2_g_0044da30[i] = av1_s9w8s2_g_0044ca80[v4 + 20 + i];
    }
    v4 += i;
    av1_s9w8s2_gp_0042be28 = av1_s9w8s2_g_0044ca80[v4 + 21];

    for (i = 0; i < 0x30; i++) {
        av1_s9w8s2_g_003e7a88[i] = av1_s9w8s2_g_0044ca80[v4 + 22 + i];
    }
    v4 += i;
    av1_s9w8s2_gp_0042bd80 = av1_s9w8s2_g_0044ca80[v4 + 23];
    av1_s9w8s2_g_0042bd84[0] = av1_s9w8s2_g_0044ca80[v4 + 24];

    for (i = 0; i < 8; i++) {
        av1_s9w8s2_g_003e7470[i] = av1_s9w8s2_g_0044ca80[v4 + 25 + i];
    }
    av1_s9w8s2_gp_0042bdb4 = av1_s9w8s2_g_0044ca80[v4 + 33];
    v4 += 34;

    vc = 0;
    v8 = 0;
    av1_s9w8s2_gp_0042bd4c = av1_s9w8s2_g_0044ca80[v4];
    for (i = 0; i < av1_s9w8s2_gp_0042bd4c; i++) {
        if (v8 == 0) {
            av1_s9w8s2_g_0044d288[vc][0] |= 0x8000;
            av1_s9w8s2_g_0044d288[vc][0] = av1_s9w8s2_g_0044ca80[v4 + 1 + i * 3];
            av1_s9w8s2_g_0044d280[vc][0] = av1_s9w8s2_g_0044ca80[v4 + 2 + i * 3];
            av1_s9w8s2_g_0044d284[vc][0] = av1_s9w8s2_g_0044ca80[v4 + 3 + i * 3];
            vc++;
        }
    }
    v4 += 1 + i * 3;
    av1_s9w8s2_gp_0042bdb8 = (u8)av1_s9w8s2_g_0044ca80[v4];
}
