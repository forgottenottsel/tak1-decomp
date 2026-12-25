#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w12s2_fn_0021ff30(void);

s32 av1_s9w12s2_00221680(AV1_REG s32 a0) {
    (void)a0;
    return av1_s9w12s2_fn_0021ff30();
}

#ifdef __cplusplus
}
#endif
