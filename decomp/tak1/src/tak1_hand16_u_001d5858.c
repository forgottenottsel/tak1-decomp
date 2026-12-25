#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[8]; s16 set_delta; s16 pad0a; s32 set; } Methods;
typedef struct { s32 pad00; s32 methods; } Meter;
typedef struct { u8 pad000[0x424]; s32 meter; } Body;
typedef struct {
    s32 body;     /* 0x00 */
    u8 pad04[0xcc];
    f32 value;    /* 0xd0 */
    u8 padd4[8];
    s32 sound;    /* 0xdc */
    u8 pade0[8];
    f32 start;    /* 0xe8 */
    f32 highest;  /* 0xec */
    u8 padf0[4];
    f32 lowest;   /* 0xf4 */
} Gauge;

extern void av1_fn_002aa0b8(s32 sound);

static __inline__ void set_meter(s32 address, const f32 *share) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Meter *)PS2_PTR(address))->methods);
    PS2_CALLFN(void, (s32, const f32 *), methods->set)(address + methods->set_delta, share);
}

/* Puts a gauge back at its start value and shows that on its body's meter. */
void func_001D5858(Gauge *self) {
    f32 share;
    if (self->sound) av1_fn_002aa0b8(self->sound);
    self->value = self->start;
    share = (self->value - self->lowest) / (self->highest - self->lowest);
    set_meter(((const Body *)PS2_PTR(self->body))->meter, &share);
}
