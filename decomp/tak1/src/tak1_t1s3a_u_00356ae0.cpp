#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif
s32 func_00356AE0(AV1_REG s32 a0, s32 a1) {
    (void)a0;
    switch (a1) {
    case 0: return 1;
    case 1: return 1;
    case 2: return 1;
    case 3: return 0;
    case 4: return 0;
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
