#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003656b8(void);
extern s32 av1_fn_00366028(void *grid, ps2_u128 pos, s32 *col, s32 *row);
extern s32 av1_fn_003664b0(void *grid, s32 col, s32 row);
extern s32 av1_fn_003836b8(void *base, s32 count, s32 size, void *compare);
extern u8 av1_g_00366010[];

/* GCC 2.x virtual-table entry: this-adjustment, then the function. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} VEntry_365e30;

typedef struct {
    u8 pad_00[0x20];
    VEntry_365e30 contains;
} VTable_365e30;

typedef struct {
    s32 id;
    s32 vtable;
} Zone_365e30;

typedef struct {
    s32 items;
    s32 count;
} ZoneList_365e30;

typedef struct {
    u8 pad_00[0x2c];
    u8 ready;
    u8 pad_2d[0xb];
    s32 cells;
    s32 global;
} Grid_365e30;

#define ZONE_VT(zone) ((VTable_365e30 *)PS2_PTR((zone)->vtable))
#define ZONE_CONTAINS(zone, pos) \
    PS2_CALLFN(s32, (s32, ps2_u128), ZONE_VT(zone)->contains.fn)(PS2_ADDR(zone) + ZONE_VT(zone)->contains.delta, pos)

/* True when pos lies outside the grid; otherwise also gives its cell. */
static __inline__ u8 grid_misses(Grid_365e30 *self, ps2_u128 pos, s32 *col, s32 *row) {
    return av1_fn_00366028(self, pos, col, row) ^ 1;
}

static __inline__ s32 list_count(const ZoneList_365e30 *list) {
    return list->count;
}

static __inline__ Zone_365e30 *list_at(const ZoneList_365e30 *list, s32 i) {
    return (Zone_365e30 *)PS2_PTR(((s32 *)PS2_PTR(list->items))[i]);
}

/* Collects up to max zones that contain pos, from the global list and then from pos's grid cell; can sort them. */
s32 func_00365E30(Grid_365e30 *self, ps2_u128 pos, s32 *out, s32 max, s32 sorted) {
    s32 col, row;
    s32 i, count;
    ZoneList_365e30 *cell;

    if (!self->ready) {
        av1_fn_003656b8();
    }
    if (grid_misses(self, pos, &col, &row)) {
        return 0;
    }
    count = 0;
    for (i = 0; i < list_count((ZoneList_365e30 *)PS2_PTR(self->global)) && count != max; i++) {
        Zone_365e30 *zone = list_at((ZoneList_365e30 *)PS2_PTR(self->global), i);

        if (ZONE_CONTAINS(zone, pos)) {
            out[count++] = PS2_ADDR(zone);
        }
    }
    cell = (ZoneList_365e30 *)PS2_PTR(((s32 *)PS2_PTR(self->cells))[av1_fn_003664b0(self, col, row)]);
    if (cell != 0) {
        for (i = 0; i < list_count(cell) && count != max; i++) {
            Zone_365e30 *zone = list_at(cell, i);

            if (ZONE_CONTAINS(zone, pos)) {
                out[count++] = PS2_ADDR(zone);
            }
        }
        if (sorted) {
            av1_fn_003836b8(out, count, 4, av1_g_00366010);
        }
    }
    return count;
}
