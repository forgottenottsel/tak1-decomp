#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern u8 av1_s9w12s3_g_0042cad0[];
extern s32 av1_s9w12s3_fn_002216e0(void *a0);

s32 av1_s9w12s3_0021c360(void) {
    return av1_s9w12s3_fn_002216e0(av1_s9w12s3_g_0042cad0);
}

#ifdef __cplusplus
}
#endif
