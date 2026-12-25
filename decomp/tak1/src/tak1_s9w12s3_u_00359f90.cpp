#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern s32 *av1_s9w12s3_fn_0035a150(s32 a0, s32 a1);

s32 av1_s9w12s3_00359f90(AV1_REG s32 *arg0, AV1_REG s32 arg1) {
    return *av1_s9w12s3_fn_0035a150(*arg0, arg1);
}

#ifdef __cplusplus
}
#endif
