#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0034c9d0(void *item, const char *name);

typedef struct {
    s32 items;           /* 0x00: pointers */
    s32 count;           /* 0x04 */
} List;

typedef struct {
    s32 list;            /* 0x00: List */
} Group;

#define LIST(group) ((const List *)PS2_PTR((group)->list))

static __inline__ s32 list_count(const List *list) {
    return list->count;
}

/* An entry of the list; a negative index means the last one. */
static __inline__ const s32 *list_at(const List *list, s32 i) {
    if (i < 0) {
        i = list->count - 1;
    } else if (i >= list->count) {
        return 0;
    }
    return &((const s32 *)PS2_PTR(list->items))[i];
}

/* Finds the first item that knows the name, and returns its answer. */
s32 func_0034DB78(const Group *self, const char *name, s32 *found) {
    s32 i;
    if (name != 0 && name[0] != 0) {
        for (i = 0; i < list_count(LIST(self)); i++) {
            s32 item = *list_at(LIST(self), i);
            s32 answer = av1_fn_0034c9d0(PS2_PTR(item), name);
            if (answer != 0) {
                if (found != 0) {
                    *found = item;
                }
                return answer;
            }
        }
    }
    if (found != 0) {
        *found = 0;
    }
    return 0;
}
