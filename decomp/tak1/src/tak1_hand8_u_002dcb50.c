#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c4438(void *queue, const char *name);
extern s32 av1_fn_002c4638(void *queue, s32 owner, s32 a2, s32 a3, u16 a4, s32 a5, u16 a6);
extern s32 av1_fn_002c4528(void *queue);
extern u8 av1_g_00444350[];

/* Queues a request for this object, under a named queue section when a name is given. */
s32 func_002DCB50(s32 self, const char *name, s32 a2, s32 a3, u16 a4, s32 a5, u16 a6) {
    s32 result;

    if (name) {
        av1_fn_002c4438(av1_g_00444350, name);
    }
    result = av1_fn_002c4638(av1_g_00444350, *(s32 *)PS2_PTR(self + 0xa4), a2, a3, a4, a5, a6);
    if (name) {
        av1_fn_002c4528(av1_g_00444350);
    }
    return result;
}
