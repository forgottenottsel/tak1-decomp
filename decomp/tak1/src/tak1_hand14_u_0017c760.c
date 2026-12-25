#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 items; s32 count; s32 capacity; } List;

extern s32 av1_gp_00423460; /* the list of open sounds */
extern s32 av1_g_004283ac;
extern const char av1_g_003f96b8[];
extern void av1_fn_0022a780(s32 log, const char *format, ...);
extern void av1_fn_002aa0b8(s32 sound);
extern void av1_fn_0021d2b8(s32 memory);

#define OPEN_LIST ((List *)PS2_PTR(av1_gp_00423460))

static __inline__ s32 list_count(const List *list) { return list->count; }

/* An item of the list: the last one for a negative index, 0 past the end. */
static __inline__ s32 *list_at(const List *list, s32 i) {
    if (i < 0) i = list->count - 1;
    else if (i >= list->count) return 0;
    return &((s32 *)PS2_PTR(list->items))[i];
}

static __inline__ void list_clear(List *list) {
    if (list->items != 0) av1_fn_0021d2b8(list->items);
    list->count = 0;
    list->capacity = 0;
    list->items = 0;
}

static __inline__ void list_delete(List *list) {
    if (list != 0) {
        if (list->items != 0) av1_fn_0021d2b8(list->items);
        av1_fn_0021d2b8(PS2_ADDR(list));
    }
}

/* Reports the sounds that are still open, closes them and frees their list. */
void func_0017C760(void) {
    s32 i;

    if (av1_gp_00423460 == 0) return;
    if (OPEN_LIST->count <= 0) return;
    av1_fn_0022a780(av1_g_004283ac, av1_g_003f96b8);
    for (i = 0; i < list_count(OPEN_LIST); i++) av1_fn_002aa0b8(*list_at(OPEN_LIST, i));
    list_clear(OPEN_LIST);
    list_delete(OPEN_LIST);
    av1_gp_00423460 = 0;
}
