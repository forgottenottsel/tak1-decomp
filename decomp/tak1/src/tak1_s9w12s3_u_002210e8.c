#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

void* av1_s9w12s3_002210e8(AV1_REG void *arg0, AV1_REG s32 arg1) {
    (*(s32 *)((u8 *)(arg0) + (4))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0))) = 0;
    (*(s8 *)((u8 *)(arg0) + (8))) = (s8)arg1;
    (*(s32 *)((u8 *)(arg0) + (0xC))) = 0;
    return arg0;
}
