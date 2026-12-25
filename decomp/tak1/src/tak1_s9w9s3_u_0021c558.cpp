#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern u32 av1_s9w9s3_fn_00381438(const char *s);
extern void av1_s9w9s3_fn_0021c478(u8 *a0);

u8 * av1_s9w9s3_0021c558(u8 *arg0) {
    u32 len;

    len = av1_s9w9s3_fn_00381438((const char *)arg0);
    if (len < 9U) {
        av1_s9w9s3_fn_0021c478(arg0);
        return arg0 + len;
    } else {
        av1_s9w9s3_fn_0021c478(arg0);
        *(arg0 + 6) = 0x7e;
        *(arg0 + 7) = 0x31;
        *(arg0 + 8) = 0;
        return arg0 + 8;
    }
}
#ifdef __cplusplus
}
#endif
