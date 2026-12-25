#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 index; s32 call; } Virtual;
typedef struct { Virtual type; Virtual destroy; } Table;
typedef struct { s32 table; } Object;
/* Destroys an object, if there is one; the other two arguments are not used. */
void func_0020DC98(void *self, void *owner, Object *object) {
    (void)self;
    (void)owner;
    if (object != 0) {
        const Virtual *destroy = &((const Table *)PS2_PTR(object->table))->destroy;
        PS2_CALLFN(void, (s32), destroy->call)(PS2_ADDR(object) + destroy->adjust);
    }
}
