#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[8]; s16 set_delta; s16 pad0a; s32 set; u8 pad10[0x28]; s16 stop_delta; s16 pad3a; s32 stop; } Methods;
typedef struct { s32 pad00; s32 methods; } Object;
typedef struct { u8 pad000[0x28]; s32 target; u8 pad02c[0x224]; u32 flags; u8 pad254[0x1c0]; s32 visibility; u8 pad418[4]; s32 speed; } Body;
typedef struct { s32 body; u8 pad0004[0x310]; s32 mover; u8 pad0318[0x338]; u8 effects[0xa78]; s32 current; } State;

enum { IS_BUSY = 4 };

#define BODY(self) ((Body *)PS2_PTR((self)->body))
#define METHODS(address) ((const Methods *)PS2_PTR(((const Object *)PS2_PTR(address))->methods))

extern void av1_fn_001f0920(void *state, s32 kind);
extern void av1_fn_00206348(void *effects, s32 first, s32 last);

static __inline__ void stop(s32 address) { PS2_CALLFN(void, (s32), METHODS(address)->stop)(address + METHODS(address)->stop_delta); }
static __inline__ void set(s32 address, const void *value) { PS2_CALLFN(void, (s32, const void *), METHODS(address)->set)(address + METHODS(address)->set_delta, value); }

/* Ends the current move: stops the mover, shows the body again at rest and clears its effects. */
void func_001E6E38(State *self) {
    u8 visible;
    s32 speed;

    self->current = 0;
    BODY(self)->flags &= ~(u32)IS_BUSY;
    stop(self->mover);
    av1_fn_001f0920(self, 0);
    visible = 1;
    set(BODY(self)->visibility, &visible);
    speed = 0;
    set(BODY(self)->speed, &speed);
    BODY(self)->target = 0;
    av1_fn_00206348(self->effects, 0, 1);
}
