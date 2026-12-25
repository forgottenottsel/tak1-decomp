#include "ps2_types.h"

typedef struct {
    u8 pad00[0xe4];
    s32 flags; /* 0xe4 */
} Spawned;

enum { SPAWNED_KEEP = 7, SPAWNED_DONE = 0x100 };

extern void av1_fn_00108120(void *spawned);              /* ends its effects */
extern void av1_fn_00108008(void *spawned, s32 flags);   /* destructor; 3 also frees the memory */

static __inline__ u64 has_flag(u64 flags, s32 bit) { return (flags >> bit) & 1; }

/* Retires a spawned object: one that must be kept is only marked as done, any other is deleted. */
void func_0010D008(void *owner, Spawned *spawned) {
    s32 flags;
    (void)owner;
    av1_fn_00108120(spawned);
    flags = spawned->flags;
    if (has_flag((u64)(s64)flags, SPAWNED_KEEP)) {
        spawned->flags = flags | SPAWNED_DONE;
    } else if (spawned != 0) {
        av1_fn_00108008(spawned, 3);
    }
}
