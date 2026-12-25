#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[8];
    s8 top;             /* 0x08 */
    u8 pad_09[0x27];
    s32 values;         /* 0x30: address of numbers, or whole numbers stored as bits */
    s32 types;          /* 0x34: address of what each value is */
} ValueStack;

typedef struct {
    u8 pad_00[0xf0];
    s32 stacks[4];      /* 0xf0: addresses */
} Script;

typedef s32 OPENTAK_MAY_ALIAS NumberBits;

/* The four bytes of a number, unconverted. */
static __inline__ s32 bits_of(f32 number) { return *(NumberBits *)&number; }

/* Takes the top value of a stack as a whole number: type 2 is a number to convert. */
s32 func_002BE098(Script *self, s32 which) {
    ValueStack *stack = (ValueStack *)PS2_PTR(self->stacks[which]);
    f32 value = ((const f32 *)PS2_PTR(stack->values))[stack->top];
    u8 type = ((const u8 *)PS2_PTR(stack->types))[stack->top];
    s32 whole;

    if (type == 2) {
        whole = (s32)value;
    } else {
        whole = bits_of(value);
    }
    stack->top--;
    return whole;
}
