#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001f5518(void *entry);
/* Lets go of one entry; the other two arguments are not used. */
void func_0020DFD8(void *self, void *owner, void *entry) {
    (void)self;
    (void)owner;
    av1_fn_001f5518(entry);
}
