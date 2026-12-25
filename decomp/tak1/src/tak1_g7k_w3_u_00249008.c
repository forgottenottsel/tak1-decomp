#include "ps2_types.h"

static inline void call_v1(u8 *obj, s32 arg) {
    u8 *vtbl = *(u8 **)(obj + 0x10);
    s32 d = *(s16 *)(vtbl + 8);
    void (*fn)(void *, s32) = *(void (**)(void *, s32))(vtbl + 0xc);
    fn(obj + d, arg);
}

void func_00249008(s32 a0, u8 *a1) {
    u8 *obj;
    u8 *list;
    u32 next;

    (void)a0;
    obj = *(u8 **)(a1 + 4);
    if (obj == (u8 *)0) {
        return;
    }
    if (*(u8 **)obj != (u8 *)0) {
        call_v1(obj, 2);
        list = *(u8 **)obj;
        if (*(s32 *)(obj + 0xc) == *(s32 *)(list + 0xc)) {
            next = *(u32 *)(obj + 4);
            *(u32 *)(list + 0x10) = next;
            if (next == 0xffffffffU) {
                *(s32 *)(list + 0xc) = 0;
            } else {
                u8 *elem = *(u8 **)list + next;
                s32 val = *(s32 *)(elem + 0xc);
                *(s32 *)(list + 0xc) = val;
                *(s32 *)(elem + 8) = val;
            }
        } else {
            *(u32 *)(*(u8 **)list + *(s32 *)(obj + 8) + 4) = *(u32 *)(obj + 4);
            if (*(u32 *)(obj + 4) != 0xffffffffU) {
                *(s32 *)(*(u8 **)list + *(u32 *)(obj + 4) + 8) = *(s32 *)(obj + 8);
            }
        }
    } else {
        call_v1(obj, 3);
    }
}
