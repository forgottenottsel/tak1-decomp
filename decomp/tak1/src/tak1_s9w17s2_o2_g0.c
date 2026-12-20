#include "ps2_types.h"

extern void *av1_s9w17s2_fn_0028bc20(void *a0, s32 a1, s32 a2, s32 a3, void *t0, s32 t1, s32 t2, s32 t3);
extern void *av1_s9w17s2_fn_0028bca0(void);
extern void av1_s9w17s2_fn_00253cf0(void *self);

void av1_s9w17s2_0028d940(void *a0, s32 a1) {
    u16 buf[8];
    void *cur;

    if (a0 != NULL) {
        *(s32 *)((u8 *)a0 + 0x10) = (*(s32 *)((u8 *)a0 + 0x10) & ~1) | (a1 & 1);
        cur = av1_s9w17s2_fn_0028bc20(a0, 0xfffe, 0, 0, buf, 0, 0, 0);
        while (cur != NULL) {
            if (buf[0] == 0x82 || buf[0] == 0x86) {
                av1_s9w17s2_fn_00253cf0(cur);
            }
            cur = av1_s9w17s2_fn_0028bca0();
        }
    }
}
