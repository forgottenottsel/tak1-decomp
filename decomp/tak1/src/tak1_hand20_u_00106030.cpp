#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

/* A list entry: an address, not necessarily aligned. */
typedef struct {
    s32 address;
} __attribute__((packed)) Entry;

struct Array {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 clear;
    u8 unique;

    Array(s32 room, s32 step) {
        data = PS2_ADDR(PS2_NEW Entry[room]);
        count = 0;
        capacity = room;
        grow = step;
        clear = 0;
        unique = 0;
    }
};

extern s32 av1_gp_0042c410[1]; /* Array */
extern s32 av1_g_0042c414; /* whether the list owns them */
extern void av1_fn_00105fe8(void *object, u32 how);
extern void av1_fn_0021d2b8(s32 memory);
extern void av1_fn_00380e38(void *dst, s32 value, u32 size);

#define OBJECTS ((Array *)PS2_PTR(av1_gp_0042c410[0]))
#define DELETE 3 /* destroy, then free */

static __inline__ s32 *array_at(Array *array, s32 at) {
    if (at < 0) at = array->count - 1;
    else if (at >= array->count) return 0;
    return (s32 *)PS2_PTR(array->data) + at;
}

static __inline__ void array_clear(Array *array) {
    if (array->clear && array->data) av1_fn_00380e38(PS2_PTR(array->data), 0, array->capacity * 4);
    array->count = 0;
}

static __inline__ void array_delete(Array *array) {
    if (array) {
        if (array->data) av1_fn_0021d2b8(array->data);
        av1_fn_0021d2b8(PS2_ADDR(array));
    }
}

static __inline__ void objects_init(s32 room, s32 step, s32 owned) {
    av1_gp_0042c410[0] = PS2_ADDR(PS2_NEW Array(room, step));
    av1_g_0042c414 = owned;
}

/* Constructs or destroys the global list of objects. */
void func_00106030(s32 construct, s32 priority) {
    if (priority == 0xffff) {
        if (construct) {
            objects_init(8, 8, 1);
        } else {
            if (av1_g_0042c414) {
                u32 count = OBJECTS->count;
                u32 i;
                for (i = 0; i < count; i++) {
                    s32 object = *array_at(OBJECTS, i);
                    if (object) av1_fn_00105fe8(PS2_PTR(object), DELETE);
                }
            }
            array_clear(OBJECTS);
            array_delete(OBJECTS);
        }
    }
}

}
