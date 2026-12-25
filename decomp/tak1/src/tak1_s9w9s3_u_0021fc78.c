#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_s9w9s3_g_0042cb10;
extern u8 av1_s9w9s3_g_0042cae0[];
extern u8 av1_s9w9s3_g_0042caf0[];
extern void av1_s9w9s3_fn_0021d098(void *a0);
extern void av1_s9w9s3_fn_002218f0(void *a0, void *a1);
extern void av1_s9w9s3_fn_002219c0(void *a0, void *a1);

struct av1_s9w9s3_21fc78_obj {
    s32 data;
    u32 f4;
    u32 f8;
    s32 dtor;
    u8 pad10[0x14];
    u32 flags;
};

void av1_s9w9s3_0021fc78(u8 *arg0) {
    if ((arg0 == (u8 *)0) || (arg0 == av1_s9w9s3_g_0042cb10)) {
        return;
    }
    if (((struct av1_s9w9s3_21fc78_obj *)arg0)->flags & 4) {
        return;
    }
    if (((struct av1_s9w9s3_21fc78_obj *)arg0)->dtor != 0) {
        PS2_CALLFN(void, (void *), ((struct av1_s9w9s3_21fc78_obj *)arg0)->dtor)(arg0);
    }
    av1_s9w9s3_fn_0021d098(PS2_PTR(((struct av1_s9w9s3_21fc78_obj *)arg0)->data));
    ((struct av1_s9w9s3_21fc78_obj *)arg0)->data = 0;
    av1_s9w9s3_fn_002219c0(av1_s9w9s3_g_0042cae0, arg0);
    av1_s9w9s3_fn_002218f0(av1_s9w9s3_g_0042caf0, arg0);
}
