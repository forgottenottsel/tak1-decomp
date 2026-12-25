#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

struct s_0035a150 {
    s32 f0;
    s32 f4;
};

#ifdef __cplusplus
extern "C" {
#endif
s32 av1_s9w11s1_0035a150(AV1_REG struct s_0035a150 *a0, AV1_REG s32 a1) {
    if (a1 < 0) {
        a1 = a0->f4 - 1;
    } else {
        if (a1 >= a0->f4) {
            return 0;
        }
    }
    return (a1 * 4) + a0->f0;
}
#ifdef __cplusplus
}
#endif
