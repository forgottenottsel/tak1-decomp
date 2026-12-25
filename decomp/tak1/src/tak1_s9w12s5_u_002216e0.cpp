#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

s32 av1_s9w12s5_002216e0(AV1_REG void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0xc);
}

#ifdef __cplusplus
}
#endif
