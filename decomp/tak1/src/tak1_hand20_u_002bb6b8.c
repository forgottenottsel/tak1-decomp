#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union { f32 number; s32 integer; } Value;

typedef struct {
    u8 pad00[0x2c];
    s32 constants;      /* 0x2c */
    u8 pad30[8];
    s32 has_operand;    /* 0x38 */
} Instruction;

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

enum { STRING = 3 };

#define VALUES(script) ((Value *)PS2_PTR((script)->values))
#define TYPES(script) ((u8 *)PS2_PTR((script)->types))
#define INSTRUCTION(script) ((const Instruction *)PS2_PTR((script)->instruction))

static __inline__ s32 next(s32 *code) {
    s32 operand = *(const s32 *)PS2_PTR(*code);
    *code += 4;
    return operand;
}

static __inline__ void set_number(Value *to, f32 number) { to->number = number; }
static __inline__ void push(Script *script, Value value, u8 type) {
    script->top++;
    set_number(&VALUES(script)[script->top], value.number);
    TYPES(script)[script->top] = type;
}

/* Script instruction: puts a constant of the script on the stack. */
s32 func_002BB6B8(const Scripts *self, s32 index, s32 *code) {
    Script *script = (Script *)PS2_PTR(self->scripts[index]);
    Value constant;

    if (script && INSTRUCTION(script)->has_operand) *code += 4;
    constant = ((const Value *)PS2_PTR(INSTRUCTION(script)->constants))[next(code)];
    push(script, constant, STRING);
    return 0;
}
