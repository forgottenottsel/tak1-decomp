#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w12s4_gp_00427e0c;

struct av1_s_0021b7d0 {
    s32 f0;
    s32 f4;
    s32 f8;
};

s32 av1_s9w12s4_0021b7d0(void *arg0) {
    struct av1_s_0021b7d0 *p;
    p = (struct av1_s_0021b7d0 *)arg0;
    av1_s9w12s4_gp_00427e0c = 0;
    return p->f8;
}

#ifdef __cplusplus
}
#endif
