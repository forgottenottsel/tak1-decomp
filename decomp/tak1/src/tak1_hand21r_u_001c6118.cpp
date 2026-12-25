#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a virtual table: what to add to the object's address, and the method. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

/* A list of numbers behind a virtual table. */
typedef struct {
    s32 unknown0;
    s32 methods; /* 0x4: Method[] */
} Numbers;

typedef struct {
    u8 pad00[0x14];
    s32 rows;    /* 0x14: Numbers */
    s32 columns; /* 0x18: Numbers */
    s32 height;  /* 0x1c */
    s32 width;   /* 0x20 */
} Table;

static __inline__ s32 numbers_get(Numbers *numbers, s32 index) {
    const Method *method = &((const Method *)PS2_PTR(numbers->methods))[1];
    return PS2_CALLFN(s32, (s32, s32), method->fn)(PS2_ADDR(numbers) + method->delta, index);
}

/* Gives the row's and the column's number for a cell; returns 0 when there is no such cell. */
extern "C" s32 av1_s9w16s6_001c6118(void *object, s32 cell, s32 *row_number, s32 *column_number) {
    Table *table = (Table *)object;
    s32 row;
    if (cell < 0) return 0;
    row = cell / table->width;
    if (row >= table->height) return 0;
    *row_number = numbers_get((Numbers *)PS2_PTR(table->rows), row);
    *column_number = numbers_get((Numbers *)PS2_PTR(table->columns), cell - row * table->width);
    return 1;
}
