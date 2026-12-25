#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

void av1_s9w12s3_003597f8(AV1_REG void *arg0, AV1_REG s32 arg1) {
    (*(s32 *)((u8 *)(arg0) + (4))) = arg1;
}

#ifdef __cplusplus
}
#endif
