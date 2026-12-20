#include "ps2_types.h"

extern void av1_s9w11s3_fn_00357d80(s32);
extern void av1_s9w11s3_fn_00358758(void *, s32);
extern void av1_s9w11s3_fn_00358218(void *, void *);

struct s_003590d8 {
    u8 pad[0x24];
    s32 f24;
    s32 f28;
    u8 f2c[1];
};

void av1_s9w11s3_003590d8(register void *a0, void *a1) {
    av1_s9w11s3_fn_00357d80(1);
    av1_s9w11s3_fn_00358758(a0, ((struct s_003590d8 *)a1)->f24);
    av1_s9w11s3_fn_00358758(a0, ((struct s_003590d8 *)a1)->f28);
    av1_s9w11s3_fn_00358218(a0, ((struct s_003590d8 *)a1)->f2c);
}
