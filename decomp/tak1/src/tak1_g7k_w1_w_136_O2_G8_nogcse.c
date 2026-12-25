#include "ps2_types.h"

extern void *av1_gp_0042bb54;
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0021d348(void *a0);

void func_003555A8(void) {
    u8 *p = (u8 *)av1_gp_0042bb54;
    if (p != NULL) {
        if (*(u8 **)(p + 0x8) != NULL) {
            s32 n = *(s32 *)(*(u8 **)(p + 0x8) + 0x4);
            s32 i;
            for (i = 0; i < n; i++) {
                u32 off = (u32)i << 2;
                void *item = *(void **)(*(u8 **)(*(u8 **)(p + 0x8) + 0x0) + off);
                if (item != NULL) {
                    av1_fn_0021d348(item);
                }
            }
            if (*(u8 **)(p + 0x8) != NULL) {
                u8 *sub = *(u8 **)(p + 0x8);
                if (*(void **)(sub + 0x0) != NULL) {
                    av1_fn_0021d2b8(*(void **)(sub + 0x0));
                }
                av1_fn_0021d2b8(sub);
            }
            *(void **)(p + 0x8) = NULL;
        }
        av1_fn_0021d2b8(p);
    }
    av1_gp_0042bb54 = NULL;
}
