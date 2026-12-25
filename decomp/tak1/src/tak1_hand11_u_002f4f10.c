#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_00381908(void *to, const void *from, s32 length);

typedef struct {
    s32 text;
    s32 is_optional;
    u8 is_active;
    u8 is_fixed;
    u8 unka[2];
} Name;

typedef struct {
    s32 count;
    s32 unk4;
    s32 active_count;
    s32 names;
    s32 longest;
} NameTable;

#define NAMES(table) ((Name *)PS2_PTR((table)->names))

enum { ALWAYS_OFF, ALWAYS_ON, BY_DEFAULT };

static __inline__ void name_allocate(Name *name, s32 length) {
    name->text = av1_fn_0021d208(length + 1);
}

/* Appends a copy of a name to the table; returns 0 when there is no memory for it. */
s32 func_002F4F10(NameTable *self, const char *text, s32 length, s32 is_required, s32 mode) {
    name_allocate(&NAMES(self)[self->count], length);
    if (!NAMES(self)[self->count].text) return 0;
    av1_fn_00381908(PS2_PTR(NAMES(self)[self->count].text), text, length);
    ((u8 *)PS2_PTR(NAMES(self)[self->count].text))[length] = 0;
    if (self->longest < length) self->longest = length;
    if (is_required) NAMES(self)[self->count].is_optional = 0;
    else NAMES(self)[self->count].is_optional = 1;
    switch (mode) {
    case ALWAYS_OFF:
        NAMES(self)[self->count].is_active = 0;
        NAMES(self)[self->count].is_fixed = 1;
        break;
    case ALWAYS_ON:
        NAMES(self)[self->count].is_active = 1;
        NAMES(self)[self->count].is_fixed = 1;
        break;
    case BY_DEFAULT:
        NAMES(self)[self->count].is_active = is_required ^ 1; /* a C++ bool in the original: 0 or 1 */
        NAMES(self)[self->count].is_fixed = 0;
        break;
    }
    if (NAMES(self)[self->count].is_active) self->active_count++;
    self->count++;
    return 1;
}
