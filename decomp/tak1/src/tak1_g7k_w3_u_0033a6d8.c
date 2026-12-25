#include "ps2_types.h"

extern u8 *av1_fn_0033a7e8(u8 *a0, s32 a1);

typedef u8 *(*FnPtr)(u8 *);
typedef void (*FnPtr2)(u8 *, s32);

#define VCALL_NODE(obj, off_this, off_fn) \
    ((*(FnPtr *)(*(u8 **)((obj) + 0x10) + (off_fn)))((obj) + *(s16 *)(*(u8 **)((obj) + 0x10) + (off_this))))

void func_0033A6D8(u8 *a0) {
    u8 *node;

    node = av1_fn_0033a7e8(a0, *(s32 *)(a0 + 0x6f7c));
    if (node == 0) {
        return;
    }
    node = VCALL_NODE(node, 0x50, 0x54);
    while (*(u8 *)(node + 0x3d0) == 0) {
        if (VCALL_NODE(node, 0x58, 0x5c) != 0) {
            node = VCALL_NODE(node, 0x50, 0x54);
        } else {
            while (VCALL_NODE(node, 0x50, 0x54) != 0) {
                node = VCALL_NODE(node, 0x58, 0x5c);
            }
        }
    }
    (*(FnPtr2 *)(*(u8 **)(a0 + 0x10) + 0x14c))(
        a0 + *(s16 *)(*(u8 **)(a0 + 0x10) + 0x148),
        *(s32 *)(node + 0x14)
    );
}
