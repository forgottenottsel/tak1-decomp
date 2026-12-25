#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

/* An empty list. */
struct List {
    s32 first;
    s32 count;
    u8 owns;
    s32 capacity;
};

struct Object {
    s32 unk00;
    List lists[3];
    s32 kind; /* 0x34 */
};

extern "C" {
extern const s32 av1_g_00428fd8; /* the kind of a new object: 0 */
}

static __inline__ void list_clear(List *list) {
    list->count = 0;
    list->first = 0;
    list->owns = 0;
    list->capacity = 0;
}

/* Sets up an object with three empty lists. */
extern "C" Object *func_0025D800(Object *object) {
    list_clear(&object->lists[0]);
    list_clear(&object->lists[1]);
    list_clear(&object->lists[2]);
    object->kind = av1_g_00428fd8;
    return object;
}
