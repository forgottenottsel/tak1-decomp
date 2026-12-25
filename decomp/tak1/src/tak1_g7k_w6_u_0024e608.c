#include "ps2_types.h"

extern s32 av1_fn_0024dea8(void);
extern u8 av1_g_003e5700[];
extern u8 av1_g_00441113[];
extern void av1_fn_0024f7b0(void);

#define GS_PMODE    (*(volatile u64 *)0x12000000)
#define GS_SMODE2   (*(volatile u64 *)0x12000020)
#define GS_DISPFB1  (*(volatile u64 *)0x12000070)
#define GS_DISPLAY1 (*(volatile u64 *)0x12000080)
#define GS_DISPFB2  (*(volatile u64 *)0x12000090)
#define GS_DISPLAY2 (*(volatile u64 *)0x120000a0)
#define GS_BGCOLOR  (*(volatile u64 *)0x120000e0)
#define GS_CSR      (*(volatile u64 *)0x12001000)

struct GsState {
    u8 pad0[0x50];
    u32 fbp[2];
    u8 pad58[0x1c];
    u8 interlace;
    u8 ffmd;
    u8 mag;
    u8 pad77;
    u32 psm[2];
    u8 pad80[0xc];
    u32 fbw;
    s32 height;
    u8 pad94[0x8];
    u32 magh;
    u32 magv;
    s32 dy;
};

#define GS (*(struct GsState *)av1_g_003e5700)

void func_0024E608(u32 buf) {
    u32 idx = buf ^ 1;
    u32 fbp;
    u32 psm;

    if (av1_fn_0024dea8() != 0) {
        idx = 0;
    }
    if (av1_g_00441113[0] != 0) {
        idx ^= 1;
    }

    fbp = GS.fbp[idx] >> 5;
    psm = GS.psm[idx];

    if (av1_fn_0024dea8() != 0) {
        av1_fn_0024f7b0();
    }

    GS_BGCOLOR = 0;
    if (GS.mag == 0) {
        GS_PMODE = 0xff21;
    } else {
        GS_PMODE = 0x8067;
    }

    GS_SMODE2 = GS.interlace | ((u64)((GS.height == 0xe0) ? 1 : GS.ffmd) << 1);

    if (GS.mag == 0) {
        GS_DISPFB1 = (u64)fbp | ((u64)(GS.fbw >> 6) << 9) | ((u64)psm << 15);
        GS_DISPLAY1 = 0x27c | ((u64)(u32)(GS.dy + 0x32) << 12)
                    | ((u64)GS.magh << 23)
                    | ((u64)GS.magv << 27)
                    | 0x001bf9ff00000000ULL;
    } else if (GS.height == 0xe0) {
        if ((GS_CSR & 0x2000) == 0) {
            GS_DISPFB1 = (u64)fbp | ((u64)(GS.fbw >> 6) << 9) | ((u64)psm << 15);
            GS_DISPLAY1 = 0x27c | ((u64)(u32)(GS.dy + 0x32) << 12)
                        | ((u64)GS.magh << 23)
                        | ((u64)GS.magv << 27)
                        | 0x001bf9ff00000000ULL;
            GS_DISPFB2 = (u64)fbp | ((u64)(GS.fbw >> 6) << 9) | ((u64)psm << 15);
            GS_DISPLAY2 = 0x27c | ((u64)(u32)(GS.dy + 0x32) << 12)
                        | ((u64)GS.magh << 23)
                        | ((u64)GS.magv << 27)
                        | 0x001bf9ff00000000ULL;
        } else {
            GS_DISPFB1 = (u64)fbp | ((u64)(GS.fbw >> 6) << 9) | ((u64)psm << 15);
            GS_DISPLAY1 = 0x27c | ((u64)(u32)(GS.dy + 0x32) << 12)
                        | ((u64)GS.magh << 23)
                        | ((u64)GS.magv << 27)
                        | 0x001bf9ff00000000ULL;
            GS_DISPFB2 = ((u64)fbp | ((u64)(GS.fbw >> 6) << 9) | ((u64)psm << 15)) | 0x0000080000000000ULL;
            GS_DISPLAY2 = 0x27c | ((u64)(u32)(GS.dy + 0x32) << 12)
                        | ((u64)GS.magh << 23)
                        | ((u64)GS.magv << 27)
                        | 0x001be9ff00000000ULL;
        }
    } else {
        GS_DISPFB1 = (u64)fbp | ((u64)(GS.fbw >> 6) << 9) | ((u64)psm << 15);
        GS_DISPLAY1 = 0x27c | ((u64)(u32)(GS.dy + 0x32) << 12)
                    | ((u64)GS.magh << 23)
                    | ((u64)GS.magv << 27)
                    | 0x001bf9ff00000000ULL;
        GS_DISPFB2 = ((u64)fbp | ((u64)(GS.fbw >> 6) << 9) | ((u64)psm << 15)) | 0x0000080000000000ULL;
        GS_DISPLAY2 = 0x280 | ((u64)(u32)(GS.dy + 0x32) << 12)
                    | ((u64)GS.magh << 23)
                    | ((u64)GS.magv << 27)
                    | 0x001be9ff00000000ULL;
    }
}
