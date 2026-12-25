#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Entry of a C++ virtual table: what to add to `this`, and the function. */
typedef struct {
    s16 adjust;
    s16 pad;
    s32 call;
} Virtual;

typedef struct {
    u8 pad_00[0x10];
    Virtual start;       /* 0x10 */
    Virtual evaluate;    /* 0x18 */
} CurveTable;

/* A value that changes along a curve. */
typedef struct {
    f32 scale;           /* 0x00 */
    f32 begin;           /* 0x04: seconds */
    s32 table;           /* 0x08: CurveTable */
    u8 pad_0c[4];
    f32 length;          /* 0x10: seconds */
} Curve;

typedef struct {
    u8 pad_00[0x48];
    Virtual now;         /* 0x48 */
} OwnerTable;

typedef struct {
    u8 pad_00[0x20];
    s32 table;           /* 0x20: OwnerTable */
} Owner;

typedef struct {
    s32 owner;           /* 0x00: Owner */
    u8 pad_04[0x4c];
    s32 state;           /* 0x50 */
    Curve in;            /* 0x54 */
    Curve out;           /* 0x68 */
    u8 pad_7c[4];
    s32 active;          /* 0x80 */
} Fade;

/* Milliseconds on the owner's clock. */
static __inline__ u32 now(const Fade *self) {
    const Owner *owner = (const Owner *)PS2_PTR(self->owner);
    const Virtual *v = &((const OwnerTable *)PS2_PTR(owner->table))->now;
    return PS2_CALLFN(u32, (s32), v->call)(PS2_ADDR(owner) + v->adjust);
}

static __inline__ f32 seconds(u32 time) {
    return (f32)time * 0.001f;
}

static __inline__ f32 curve_value(const Curve *curve, u32 time) {
    const Virtual *v = &((const CurveTable *)PS2_PTR(curve->table))->evaluate;
    return curve->scale * PS2_CALLFN(f32, (s32, f32), v->call)(PS2_ADDR(curve) + v->adjust, seconds(time) - curve->begin);
}

static __inline__ void curve_start(Curve *curve, u32 time) {
    const Virtual *v = &((const CurveTable *)PS2_PTR(curve->table))->start;
    PS2_CALLFN(void, (s32, f32), v->call)(PS2_ADDR(curve) + v->adjust, seconds(time));
}

static __inline__ void curve_set(Curve *curve, f32 length) {
    curve->length = length;
}

/* Starts to fade out from the present value. Returns whether there was anything to fade. */
s32 func_0034DF28(Fade *self, f32 length) {
    f32 scale;
    if (self->active == 0) {
        return 0;
    }
    if (self->state == 0) {
        scale = curve_value(&self->in, now(self));
    } else if (self->state == 1) {
        scale = curve_value(&self->out, now(self));
    } else {
        scale = 1.0f;
    }
    self->state = 1;
    curve_set(&self->out, length);
    self->out.scale = scale;
    curve_start(&self->out, now(self));
    return 1;
}
