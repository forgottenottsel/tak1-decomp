#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union { f32 number; s32 integer; } Value;

typedef struct { u8 pad00[0x38]; s32 has_operand; } Instruction;

/* A running script: its values and their types are two stacks. */
typedef struct {
    u8 pad00[8];
    s8 top;             /* 0x08 */
    u8 pad09[0x13];
    s32 instruction;    /* 0x1c */
    u8 pad20[0x10];
    s32 values;         /* 0x30 */
    s32 types;          /* 0x34 */
} Script;

typedef struct { u8 pad00[0xf0]; s32 scripts[4]; } Scripts;

enum { INTEGER = 1, NUMBER = 2 };

#define VALUES(script) ((Value *)PS2_PTR((script)->values))
#define TYPES(script) ((u8 *)PS2_PTR((script)->types))

/* Script instruction: divides the value below the top by the top one, as integers when both are. */
s32 func_002BBD80(const Scripts *self, s32 index, s32 *code) {
    Script *script = (Script *)PS2_PTR(self->scripts[index]);
    const u8 *type;
    Value *left, *right;
    u8 right_type, left_type;

    if (script && ((const Instruction *)PS2_PTR(script->instruction))->has_operand) *code += 4;
    type = &TYPES(script)[script->top];
    right_type = type[0];
    left_type = type[-1];
    right = &VALUES(script)[script->top];
    left = &VALUES(script)[--script->top];
    if (right_type == left_type && right_type == INTEGER) {
        left->integer = left->integer / right->integer;
        TYPES(script)[script->top] = right_type;
    } else {
        if (right_type != left_type) {
            if (right_type == INTEGER) right->number = (f32)right->integer;
            else left->number = (f32)left->integer;
        }
        left->number = left->number / right->number;
        TYPES(script)[script->top] = NUMBER;
    }
    return 0;
}
