#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w12s3_fn_00359f48(s32 a0);

s32 av1_s9w12s3_00359d30(AV1_REG s32 *arg0) {
    return av1_s9w12s3_fn_00359f48(*arg0);
}

#ifdef __cplusplus
}
#endif
