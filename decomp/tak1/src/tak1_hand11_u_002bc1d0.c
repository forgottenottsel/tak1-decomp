#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* One script thread: a stack of 32-bit cells and a type for each cell. */
typedef struct {
    u8 pad00[0x38];
    s32 has_operand; /* 0x38 */
} Operator;

typedef struct {
    u8 pad00[8];
    s8 top; /* 0x08 */
    u8 pad09[0x13];
    s32 op; /* 0x1c */
    u8 pad20[0x10];
    s32 cells; /* 0x30 */
    s32 types; /* 0x34 */
} Thread;

typedef struct {
    u8 pad00[0xf0];
    s32 threads[4]; /* 0xf0 */
} Machine;

typedef union {
    s32 i;
    f32 f;
} Cell;

enum { CELL_INT = 1 };

/* Logical "or" of the two cells on top of the stack; the result is an integer cell. */
s32 func_002BC1D0(const Machine *machine, s32 index, s32 *code) {
    Thread *thread = (Thread *)PS2_PTR(machine->threads[index]);
    Cell *right;
    Cell *left;
    const u8 *type;
    u8 right_type;
    u8 left_type;

    if (thread != NULL && ((const Operator *)PS2_PTR(thread->op))->has_operand != 0) *code += 4;

    type = (const u8 *)PS2_PTR(thread->types) + thread->top;
    right = (Cell *)PS2_PTR(thread->cells) + thread->top;
    left = (Cell *)PS2_PTR(thread->cells) + (thread->top - 1);
    right_type = type[0];
    left_type = type[-1];
    if (right_type == CELL_INT) right->f = (f32)right->i;
    if (left_type == CELL_INT) left->f = (f32)((const Cell *)PS2_PTR(thread->cells))[thread->top - 1].i;

    thread->top--;
    if (right->f != 0.0f || left->f != 0.0f) ((Cell *)PS2_PTR(thread->cells))[thread->top].i = 1;
    else ((Cell *)PS2_PTR(thread->cells))[thread->top].i = 0;
    ((u8 *)PS2_PTR(thread->types))[thread->top] = CELL_INT;
    return 0;
}
