#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d098(void *a0);
extern void av1_fn_0021d348(void *a0);

struct SlotHolder {
    u8 pad[0xf0];
    s32 slots[1]; /* u8 * */
};

void func_002B8610(struct SlotHolder *a0, s32 a1) {
    u8 *obj = (u8 *)PS2_PTR(a0->slots[a1]);
    if (*(void **)(obj + 0x28) != (void *)0) {
        u32 i;
        for (i = 0; i < *(u32 *)(*(u8 **)(obj + 0x1c) + 0x14); i++) {
            if (((u8 *)*(u8 **)(obj + 0x2c))[i] == 5) {
                u32 off = i * 4;
                av1_fn_0021d098(*(void **)(*(u8 **)(obj + 0x28) + off));
            }
        }
    }
    if (obj != (u8 *)0) {
        if (*(void **)(obj + 0x20) != (void *)0) {
            av1_fn_0021d348(*(void **)(obj + 0x20));
            *(void **)(obj + 0x20) = (void *)0;
        } else if (*(void **)(obj + 0x28) != (void *)0) {
            av1_fn_0021d348(*(void **)(obj + 0x28));
            *(void **)(obj + 0x28) = (void *)0;
        } else if (*(void **)(obj + 0x2c) != (void *)0) {
            av1_fn_0021d348(*(void **)(obj + 0x2c));
            *(void **)(obj + 0x2c) = (void *)0;
        } else if (*(void **)(obj + 0x30) != (void *)0) {
            av1_fn_0021d348(*(void **)(obj + 0x30));
            *(void **)(obj + 0x30) = (void *)0;
        } else if (*(void **)(obj + 0x38) != (void *)0) {
            av1_fn_0021d348(*(void **)(obj + 0x38));
            *(void **)(obj + 0x38) = (void *)0;
        }
        av1_fn_0021d098(obj);
    }
    a0->slots[a1] = PS2_ADDR((u8 *)0);
}
