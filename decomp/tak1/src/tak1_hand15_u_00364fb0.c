#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vector;

typedef struct {
    s32 kind;
    Vector low;  /* 0x04 */
    Vector high; /* 0x10 */
} Box;

typedef struct {
    s32 count;       /* 0x00 */
    s32 pad04[3];
    s32 methods;   /* 0x10 */
    s32 pad14[3];
    s32 kinds;       /* 0x20 */
    s32 pad24[3];
    s32 box;        /* 0x30 */
    s32 result;    /* 0x34 */
    s32 found;       /* 0x38 */
    s32 pad3c;
} Query;

#define BOX 3
#define FAR 10000.0f

extern u8 av1_g_0040f118[];
extern u8 av1_g_00408e68[];
extern s32 av1_fn_0022fd38(void *query);

/* Finds what is over or under a rectangle: its low x and z, then its high x and z. */
void func_00364FB0(u8 *finder, f32 *rectangle) {
    Box box;
    Query query;
    Vector *low = &box.low;
    Vector *high = &box.high;

    box.kind = BOX;
    low->x = rectangle[0];
    low->y = -FAR;
    low->z = rectangle[1];
    high->x = rectangle[2];
    high->y = FAR;
    high->z = rectangle[3];
    query.count = 0;
    query.methods = PS2_ADDR(av1_g_00408e68); /* the constructor of the class it is based on */
    query.kinds = 6;
    query.methods = PS2_ADDR(av1_g_0040f118);
    query.box = PS2_ADDR(&box);
    query.result = PS2_ADDR(finder + 8);
    query.found = 0;
    av1_fn_0022fd38(&query);
    query.methods = PS2_ADDR(av1_g_00408e68);
}
