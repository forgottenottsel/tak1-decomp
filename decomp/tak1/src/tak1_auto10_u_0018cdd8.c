#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0028e390(void *p0);
extern void av1_fn_0028e3a0(void *p0);

/* Walk n object pointers; on != 0 calls 0028e390, else clears +0x8c and calls 0028e3a0. */
void func_0018CDD8(u8 **arr, s32 n, s32 on)
{
    u8 **p;
    s32 c;

    if (arr == 0 || n <= 0) {
        return;
    }
    p = arr;
    c = n;
    do {
        if (*p != 0) {
            if (on != 0) {
                av1_fn_0028e390(*p);
            } else {
                *(s32 *)(*p + 0x8c) = 0;
                av1_fn_0028e3a0(*p);
            }
        }
        p++;
        c--;
    } while (c != 0);
}
