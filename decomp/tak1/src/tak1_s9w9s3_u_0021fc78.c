#include "ps2_types.h"

extern u8 *av1_s9w9s3_g_0042cb10;
extern u8 av1_s9w9s3_g_0042cae0[];
extern u8 av1_s9w9s3_g_0042caf0[];
extern void av1_s9w9s3_fn_0021d098(void *a0);
extern void av1_s9w9s3_fn_002218f0(void *a0, void *a1);
extern void av1_s9w9s3_fn_002219c0(void *a0, void *a1);

struct av1_s9w9s3_21fc78_obj {
    void *data;
    u32 f4;
    u32 f8;
    void (*dtor)(void *);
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
        ((struct av1_s9w9s3_21fc78_obj *)arg0)->dtor(arg0);
    }
    av1_s9w9s3_fn_0021d098(((struct av1_s9w9s3_21fc78_obj *)arg0)->data);
    ((struct av1_s9w9s3_21fc78_obj *)arg0)->data = (void *)0;
    av1_s9w9s3_fn_002219c0(av1_s9w9s3_g_0042cae0, arg0);
    av1_s9w9s3_fn_002218f0(av1_s9w9s3_g_0042caf0, arg0);
}
