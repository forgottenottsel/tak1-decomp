#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    u8 pad_00[0x38];
    s32 has_line;    /* 0x38 */
} Code;

typedef union { s32 i; f32 f; } Value;

typedef struct {
    u8 pad_00[8];
    s8 top;          /* 0x08 */
    u8 pad_09[0x13];
    s32 code;        /* 0x1c: Code */
    u8 pad_20[0x10];
    s32 values;      /* 0x30: Value[] */
    s32 types;       /* 0x34: u8[], 1 is an integer */
} Thread;

typedef struct {
    u8 pad_000[0xf0];
    s32 threads[34]; /* 0x0f0: Thread */
} Machine;

#define INTEGER 1

/* Puts a value on the stack; the type tells which member of a Value it is. */
static __inline__ void push(Thread *t, f32 value, u8 type) {
    t->top++;
    ((Value *)PS2_PTR(t->values))[t->top].f = value;
    ((u8 *)PS2_PTR(t->types))[t->top] = type;
}

/* Compares b with a: -1, 0 or 1. If only one is an integer, it is converted to a float first. */
static __inline__ s32 compare(Value *a, u8 a_type, Value *b, u8 b_type) {
    if (a_type == INTEGER) {
        if (b_type == INTEGER) {
            if (b->i < a->i) {
                return -1;
            }
            if (a->i < b->i) {
                return 1;
            }
            return 0;
        }
        a->f = (f32)a->i;
    }
    if (b_type == INTEGER) {
        b->f = (f32)b->i;
    }
    if (b->f < a->f) {
        return -1;
    }
    if (a->f < b->f) {
        return 1;
    }
    return 0;
}

/* Script operation: replaces the two values on top of the stack by the result of comparing them. */
s32 func_002BC498(Machine *m, s32 thread, s32 *pc) {
    Thread *t = (Thread *)PS2_PTR(m->threads[thread]);
    Value *a, *b;
    u8 a_type, b_type;
    Value result;
    if (t != 0 && ((Code *)PS2_PTR(t->code))->has_line != 0) {
        *pc += 4;
    }
    b = &((Value *)PS2_PTR(t->values))[t->top];
    b_type = ((u8 *)PS2_PTR(t->types))[t->top];
    t->top--;
    a = &((Value *)PS2_PTR(t->values))[t->top];
    a_type = ((u8 *)PS2_PTR(t->types))[t->top];
    t->top--;
    result.i = compare(b, b_type, a, a_type);
    push(t, result.f, INTEGER);
    return 0;
}
