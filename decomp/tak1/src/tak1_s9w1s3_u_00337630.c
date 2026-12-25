#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad0[0x10];
    s32 vtbl;
    u8 pad1[0xD0 - 0x14];
    u8 unkD0[0x280 - 0xD0];
    s32 arr0[18];
    s32 arr1[18];
    s32 arr2[18];
    s32 arr3[18];
    u8 unk3A0[0x3D0 - 0x3A0];
    s32 arr4[18];
    s32 arr5[18];
    u8 pad2[0x464 - 0x460];
    u8 unk464;
    u8 pad3[0x470 - 0x465];
    s32 unk470;
    s32 unk474;
} S337630;

extern s32 av1_s9w1s3_gp_0042b8d8;
extern u8 av1_s9w1s3_g_00417cc0[];
extern void *av1_s9w1s3_fn_00334288(u8 *a0);
extern void *av1_s9w1s3_fn_00336818(void *a0);
extern void av1_s9w1s3_fn_0033f410(u8 *a0);

u8 * av1_s9w1s3_00337630(u8 *arg0_raw) {
    S337630 *arg0 = (S337630 *)arg0_raw;
    s32 i;

    av1_s9w1s3_fn_00336818(arg0);
    arg0->vtbl = PS2_ADDR(av1_s9w1s3_g_00417cc0);
    av1_s9w1s3_fn_0033f410(arg0->unkD0);
    av1_s9w1s3_fn_00334288(arg0->unk3A0);
    arg0->unk464 = 0;
    arg0->unk470 = 0;
    arg0->unk474 = 0;
    for (i = 0; i < 18; i++) {
        arg0->arr0[i] = 0;
        arg0->arr1[i] = 0;
        arg0->arr2[i] = 0;
        arg0->arr3[i] = 0;
        arg0->arr4[i] = 0;
        arg0->arr5[i] = 0;
    }
    av1_s9w1s3_gp_0042b8d8 += 0x480;
    return arg0_raw;
}
