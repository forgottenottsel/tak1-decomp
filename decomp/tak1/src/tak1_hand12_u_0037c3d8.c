#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u32 low; u32 high; } Range;
typedef struct { s32 next; s32 item; } Link;
typedef struct { u32 index; s32 range; } Reference;
typedef struct { s32 ranges; s32 references; } Table;

extern s32 av1_fn_0021d158(s32 size); /* operator new */

static __inline__ s32 contains(const Range *range, u32 address) {
    return address >= range->low && address < range->high;
}

static __inline__ Reference *reference_init(Reference *self, Range *range, u32 address) {
    self->index = (address - range->low) >> 3;
    self->range = PS2_ADDR(range);
    return self;
}

static __inline__ void add_reference(Table *self, Reference *reference) {
    Link *link = (Link *)PS2_PTR(av1_fn_0021d158(8));
    s32 next = self->references;
    self->references = PS2_ADDR(link);
    link->next = next;
    link->item = PS2_ADDR(reference);
}

/* Makes a reference to the 8-byte entry at address, for the range that holds it, and adds it to the table's list; 0 if there is none. */
s32 func_0037C3D8(Table *self, u32 address) {
    Reference *reference = 0;
    Link *link;

    for (link = (Link *)PS2_PTR(self->ranges); link; link = (Link *)PS2_PTR(link->next)) {
        Range *range = (Range *)PS2_PTR(link->item);
        if (contains(range, address) && ((address - range->low) & 7) == 0) {
            reference = reference_init((Reference *)PS2_PTR(av1_fn_0021d158(8)), range, address);
            add_reference(self, reference);
        }
    }
    return PS2_ADDR(reference);
}
