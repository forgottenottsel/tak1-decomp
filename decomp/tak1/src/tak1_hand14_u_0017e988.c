#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 y, z, x; u8 pad0c[0xc]; } Slot;
typedef struct { u8 pad000[0x4ac]; Slot slots[1]; } Holder;

extern s32 av1_fn_002be098(s32 thread, s32 stack);
extern f32 av1_fn_002be0f8(s32 thread, s32 stack);

static __inline__ void set_x(Holder *h, s32 i, f32 x) { h->slots[i].x = x; }
static __inline__ void set_y(Holder *h, s32 i, f32 y) { h->slots[i].y = y; }
static __inline__ void set_z(Holder *h, s32 i, f32 z) { h->slots[i].z = z; }

/* Script call: takes an index and three numbers from the stack and stores them in that slot of the thread's object. */
void func_0017E988(s32 thread, s32 stack) {
    s32 i = av1_fn_002be098(thread, stack);
    f32 x = av1_fn_002be0f8(thread, stack);
    f32 y = av1_fn_002be0f8(thread, stack);
    f32 z = av1_fn_002be0f8(thread, stack);
    Holder *holder = (Holder *)PS2_PTR(*(const s32 *)PS2_PTR(thread + 0xc8));

    set_x(holder, i, x);
    set_y(holder, i, y);
    set_z(holder, i, z);
}
