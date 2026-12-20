#include "ps2_types.h"

typedef struct {
    f32 f[8];
    s32 i[2];
} Av1Item40;

void av1_s9w14s6_001feac0(u8 *arg0, s32 arg1, s32 arg2, Av1Item40 *arg3) {
    u8 *obj;
    u8 *vtbl;
    s32 idx;

    obj = *(u8 **)arg0;
    vtbl = *(u8 **)(obj + 0x10);
    idx = (*(s32 (**)(void *, s32, s32))(void *)(vtbl + 0x2C))(obj + *(s16 *)(vtbl + 0x28), arg1, arg2);
    if (idx >= 0) {
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].f[0] = arg3->f[0];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].f[1] = arg3->f[1];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].f[2] = arg3->f[2];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].f[3] = arg3->f[3];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].f[4] = arg3->f[4];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].f[5] = arg3->f[5];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].f[6] = arg3->f[6];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].f[7] = arg3->f[7];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].i[0] = arg3->i[0];
        ((Av1Item40 *)(*(u8 **)(arg0 + 0x2C)))[idx].i[1] = arg3->i[1];
    }
}
