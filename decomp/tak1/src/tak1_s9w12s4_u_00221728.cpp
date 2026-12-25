#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

s32 av1_s9w12s4_00221728(AV1_REG s32 *arg0) {
    return (*arg0 == 0);
}

#ifdef __cplusplus
}
#endif
