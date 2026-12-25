#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A value of the script language. */
typedef struct {
    s32 kind;    /* 0x00 */
    u8 pad04[8];
    s32 list;    /* 0x0c */
    s32 memory;  /* 0x10 */
} Value;

enum { KIND_NONE = 0, KIND_LIST = 0x11, KIND_LIST_ITEM, KIND_LIST_END, KIND_BLOCK = 0x21, KIND_BLOCK_ITEM, KIND_BLOCK_END };

extern "C" {
extern void av1_fn_0021b658(void *list);
/* gives memory back */
extern void av1_fn_0021d098(void *memory);
}

/* Clears a value and gives back what it owns. */
extern "C" void func_002194C0(Value *value) {
    switch (value->kind) {
    case KIND_NONE:
        return;
    case KIND_LIST:
        av1_fn_0021b658(PS2_PTR(value->list));
        break;
    case KIND_BLOCK:
        av1_fn_0021d098(PS2_PTR(value->memory));
        break;
    case KIND_LIST_ITEM:
    case KIND_LIST_END:
    case KIND_BLOCK_ITEM:
        break;
    case KIND_BLOCK_END:
        break;
    default:
        break;
    }
    value->kind = KIND_NONE;
}
