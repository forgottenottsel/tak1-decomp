#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xc]; s32 sound; } Body;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x54];
    s32 body;          /* 0x0a4 */
    u8 pad0a8[0x78c];
    u8 is_active : 1;  /* 0x834 */
} Actor;

extern void av1_fn_00196fa8(s32 self);
extern void av1_fn_0032d7e0(s32 self);
extern void av1_fn_002bfd60(s32 sound);

static __inline__ u8 is_active(const Actor *actor) { return actor->is_active; }

/* Per-frame update, only while the actor is active. */
void func_00199128(s32 self) {
    const Actor *actor = (const Actor *)PS2_PTR(self);

    if (is_active(actor)) {
        av1_fn_00196fa8(self);
        av1_fn_0032d7e0(self);
        av1_fn_002bfd60(((const Body *)PS2_PTR(actor->body))->sound);
    }
}
