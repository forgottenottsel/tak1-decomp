#include "ps2_types.h"
#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif
#ifdef __cplusplus
extern "C" {
#endif
s32 av1_s9w12s1_00359f48(AV1_REG u8 *a0) {
    return *(s32 *)(a0 + 4);
}
#ifdef __cplusplus
}
#endif
