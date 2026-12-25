#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

struct av1_s_00218a00 {
    s32 f0;
    s32 f4;
};

s32 av1_s9w12s4_00218a00(void *arg0) {
    struct av1_s_00218a00 *p;
    p = (struct av1_s_00218a00 *)arg0;
    if (p == 0) {
        return -1;
    }
    return p->f4;
}

#ifdef __cplusplus
}
#endif
