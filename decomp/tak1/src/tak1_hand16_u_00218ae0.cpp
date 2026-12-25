#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 kind;
    s32 pad4[2];
    s32 of; /* 0xc: the type this one is made from */
} Type;

/* The type that another type is made from, looking through one kind of wrapper; 0 when it has none. */
extern "C" s32 func_00218AE0(s32 address) {
    const Type *type = (const Type *)PS2_PTR(address);
    switch (type->kind) {
    case 0x13:
        return func_00218AE0(type->of);
    case 0x11:
    case 0x12:
        return type->of;
    case 0x21:
    case 0x22:
    case 0x23:
        return 0;
    default:
        return 0;
    }
}
