#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_c2_g_00414718[];
extern void av1_c2_fn_0021d2b8(void *a0);
extern void av1_c2_fn_0021d348(void *a0);

struct Obj209D38 {
    s32 vtbl;     /* 0x00 */
    s32 f04;      /* 0x04 */
    s32 count1;     /* 0x08 */
    s32 count2;     /* 0x0c */
    s32 arr1;    /* 0x10 */
    s32 arr2;    /* 0x14 */
    s32 f18;      /* 0x18 */
};

void av1_c2_002fde18(struct Obj209D38 *a0, s32 a1) {
    s32 i;

    a0->vtbl = PS2_ADDR(av1_c2_g_00414718);
    av1_c2_fn_0021d2b8(PS2_PTR(a0->f18));
    for (i = 0; i < a0->count1; i++) {
        av1_c2_fn_0021d2b8(((void **)PS2_PTR(a0->arr1))[i]);
    }
    if (a0->arr1 != 0) {
        av1_c2_fn_0021d348((void **)PS2_PTR(a0->arr1));
    }
    a0->arr1 = 0;
    a0->count1 = 0;
    for (i = 0; i < a0->count2; i++) {
        av1_c2_fn_0021d2b8(((void **)PS2_PTR(a0->arr2))[i]);
    }
    if (a0->arr2 != 0) {
        av1_c2_fn_0021d348((void **)PS2_PTR(a0->arr2));
    }
    a0->arr2 = 0;
    a0->count2 = 0;
    if (a0->f04 != 0) {
        av1_c2_fn_0021d348(PS2_PTR(a0->f04));
        a0->f04 = 0;
    }
    if (a1 & 1) {
        av1_c2_fn_0021d2b8(a0);
    }
}
