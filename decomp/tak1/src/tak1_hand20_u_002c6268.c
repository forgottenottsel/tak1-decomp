#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 name;
    u8 is_used;
    u8 pad05[3];
} Entry;

typedef struct {
    s32 count;
    u8 pad04[4];
    s32 entries;        /* 0x08 */
} NameList;

extern void *av1_fn_0021d208(s32 size);
extern void *av1_fn_00381908(void *to, const void *from, s32 size);

#define ENTRIES(self) ((Entry *)PS2_PTR((self)->entries))
#define LAST(self) (ENTRIES(self)[(self)->count])

static __inline__ void make_room(Entry *entry, s32 size) { entry->name = PS2_ADDR(av1_fn_0021d208(size)); }

/* Adds a copy of a name to the list. Tells whether there was memory for it. */
s32 func_002C6268(NameList *self, const u8 *name, s32 length) {
    make_room(&LAST(self), length + 1);
    if (!LAST(self).name) return 0;
    av1_fn_00381908(PS2_PTR(LAST(self).name), name, length);
    ((u8 *)PS2_PTR(LAST(self).name))[length] = 0;
    LAST(self).is_used = 0;
    self->count++;
    return 1;
}
