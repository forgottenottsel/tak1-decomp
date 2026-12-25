#include "ps2_types.h"

extern s32 av1_fn_003811d0(const char *s1, const char *s2);
typedef s32 (*VFn_2c59d0)(void *);

void *func_002C59D0(u8 **a0, const char *a1, s32 a2) {
    if (a1 != (const char *)0 && *a1 != '\0') {
        u8 *n;
        for (n = *a0; n != (u8 *)0; n = *(u8 **)(n + 0x20)) {
            const char *name = *(const char **)(n + 0x1c);
            if (name != (const char *)0 && *name != '\0' && av1_fn_003811d0(a1, name) == 0) {
                u8 *vt = *(u8 **)(n + 0x18);
                if (a2 == (*(VFn_2c59d0 *)(vt + 0x24))(n + *(s16 *)(vt + 0x20))) {
                    return n;
                }
            }
        }
    }
    return (void *)0;
}
