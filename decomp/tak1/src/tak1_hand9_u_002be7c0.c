#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d098(s32 object);

enum { TYPE_INT = 1, TYPE_FLOAT = 2, TYPE_NULL = 3, TYPE_OBJECT = 5 };

typedef union { f32 f; s32 i; } Value;
typedef struct {
    u8 pad00[8];
    s8 top;
    u8 pad09[0x1f];
    s32 variables;      /* s32 [] */
    s32 variable_types; /* u8 [] */
    s32 stack;          /* Value [] */
    s32 stack_types;    /* u8 [] */
} Script;

/* Converts the value on top of the script stack to the type of the variable it is about to be stored in. */
void func_002BE7C0(Script *self, s32 index) {
    u8 *variable_type = (u8 *)PS2_PTR(self->variable_types + index);
    s32 top = self->top;
    u8 value_type = ((u8 *)PS2_PTR(self->stack_types))[top];
    u8 type;

    if (*variable_type != value_type) {
        type = *variable_type;
        switch (type) {
        case TYPE_INT:
            if (value_type == TYPE_FLOAT) {
                Value *value = (Value *)PS2_PTR(top * 4 + self->stack);
                f32 number = value->f;
                PS2_FPU_MTC1(number, (s32)number);
                value->f = number;
                ((u8 *)PS2_PTR(self->stack_types))[self->top] = (u8)type;
            }
            break;
        case TYPE_FLOAT:
            if (value_type == TYPE_INT) {
                Value *value = (Value *)PS2_PTR(self->stack) + top;
                value->f = (f32)value->i;
                ((u8 *)PS2_PTR(self->stack_types))[self->top] = (u8)type;
            }
            break;
        case TYPE_OBJECT:
            if (value_type == type) {
                const s32 *object = (const s32 *)PS2_PTR(self->variables + index * 4);
                av1_fn_0021d098(*object);
            }
            break;
        case TYPE_NULL:
            if (value_type == TYPE_OBJECT) *variable_type = (u8)value_type;
            break;
        }
    }
}
