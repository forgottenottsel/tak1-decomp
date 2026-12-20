#include "ps2_types.h"

extern void av1_s9w16s2_fn_00151640(u8 *a0, u8 *a1);
extern u8 *av1_s9w16s2_fn_002be098(s32 a0, s32 a1);

#if defined(__mips__)
#define AV1_INLINE __inline__
#else
#define AV1_INLINE inline
#endif

static AV1_INLINE void av1_helper_00160018(u8 *sub, u8 *s2, s32 flag) {
    av1_s9w16s2_fn_00151640(sub + 0x40, s2);
    *(s32 *)(sub + 0x23c) = flag;
}

void av1_s9w16s2_00160018(s32 a0, s32 a1) {
    u8 *s2 = av1_s9w16s2_fn_002be098(a0, a1);
    s32 flag = 1;
    u8 *obj = av1_s9w16s2_fn_002be098(a0, a1);
    av1_helper_00160018(obj + 0x3e50, s2, flag);
}
