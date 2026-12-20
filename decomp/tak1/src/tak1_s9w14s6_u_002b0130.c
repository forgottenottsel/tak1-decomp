#include "ps2_types.h"

extern u8 av1_s9w14s6_g_00441148[];
extern void *av1_s9w14s6_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_s9w14s6_fn_0021f030(void *a0, void *a1);
extern void av1_s9w14s6_fn_0021f078(void *arg0, void *arg1, s32 arg2, s32 arg3);
extern void av1_s9w14s6_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    void *f0;
    void *f4;
    u8 pad1[8];
    u8 f10[16];
    s32 f20;
    s8 f24;
    u8 pad2[11];
} Av1Obj30;

void av1_s9w14s6_002b0130(s32 arg0) {
    void *node;

    av1_s9w14s6_fn_00380e38(av1_s9w14s6_g_00441148, 0, 0x30);
    ((Av1Obj30 *)av1_s9w14s6_g_00441148)->f20 = arg0;
    ((Av1Obj30 *)av1_s9w14s6_g_00441148)->f0 = av1_s9w14s6_fn_0021ca78(arg0 * 0xB0, 0x10, 0);
    av1_s9w14s6_fn_0021f030(&((Av1Obj30 *)av1_s9w14s6_g_00441148)->f4, NULL);
    av1_s9w14s6_fn_0021f078(&((Av1Obj30 *)av1_s9w14s6_g_00441148)->f4, ((Av1Obj30 *)av1_s9w14s6_g_00441148)->f0, ((Av1Obj30 *)av1_s9w14s6_g_00441148)->f20, 0xB0);
    av1_s9w14s6_fn_0021f030(((Av1Obj30 *)av1_s9w14s6_g_00441148)->f10, NULL);
    node = ((Av1Obj30 *)av1_s9w14s6_g_00441148)->f4;
    while (node != NULL) {
        *(s32 *)((u8 *)node + 0xA0) = 0;
        node = *(void **)node;
    }
    ((Av1Obj30 *)av1_s9w14s6_g_00441148)->f24 = 1;
}
