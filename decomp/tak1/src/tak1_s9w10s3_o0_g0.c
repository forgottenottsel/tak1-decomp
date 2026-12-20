#include "ps2_types.h"

extern s32 av1_s9w10s3_fn_00356970(u8 *self);
extern u8 av1_s9w10s3_g_0041a908[];
extern void av1_s9w10s3_fn_0034cc88(u8 *a0, s32 a1);
extern void av1_s9w10s3_fn_00359910(u8 *self, s32 a1);
extern void av1_s9w10s3_fn_00359be8(u8 *arg0, s32 arg1);

void av1_s9w10s3_003566a8(register u8 *self, s32 a1)
{
    *(u8 **)(self + 0x20) = av1_s9w10s3_g_0041a908;
    av1_s9w10s3_fn_00356970(self);
    av1_s9w10s3_fn_00359910(self + 0xca4, 2);
    av1_s9w10s3_fn_00359be8(self + 0x48, 2);
    av1_s9w10s3_fn_0034cc88(self, a1);
}
