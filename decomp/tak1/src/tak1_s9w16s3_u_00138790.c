#include "ps2_types.h"

extern u8 *av1_s9w16s3_fn_00139320(u8 *a0);
extern u8 av1_s9w16s3_g_00422160[];
extern u8 av1_s9w16s3_g_00422168[];
extern void av1_s9w16s3_fn_00380ef8(u8 *dst, u8 *src);

struct S8 {
    u8 b[8];
};

u8 *av1_s9w16s3_00138790(u8 *arg0, u8 *arg1, u8 *arg2) {
    *(struct S8 *)arg1 = *(struct S8 *)av1_s9w16s3_g_00422160;
    av1_s9w16s3_fn_00380ef8(arg1, av1_s9w16s3_fn_00139320(arg0));
    av1_s9w16s3_fn_00380ef8(arg1, av1_s9w16s3_g_00422168);
    av1_s9w16s3_fn_00380ef8(arg1, arg2);
    return arg1;
}
