#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

extern void av1_s9w12s3_fn_003597b8(s32 a0, s32 a1);
extern void av1_s9w12s3_fn_003597f8(s32 a0, s32 a1);

s32 av1_s9w12s3_00359838(AV1_REG s32 arg0, AV1_REG s32 arg1, AV1_REG s32 arg2) {
    av1_s9w12s3_fn_003597b8(arg0, arg1);
    av1_s9w12s3_fn_003597f8(arg0, arg2);
    return arg0;
}
