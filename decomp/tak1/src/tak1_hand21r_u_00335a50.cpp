#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_s9w12s3_fn_0033f838(void *part, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
}

/* An entry of a virtual table: what to add to the object's address, and the method. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

/* Something drawn from four parts. */
typedef struct {
    u8 pad000[0x1a0];
    s32 methods; /* 0x1a0: Method[] */
    u8 pad1a4[0xc];
    u8 parts[4][0x1b0]; /* 0x1b0 */
} Panel;

static __inline__ void panel_unknown_080(Panel *self, f32 x, f32 y) {
    const Method *method = &((const Method *)PS2_PTR(self->methods))[16];
    PS2_CALLFN(void, (s32, f32, f32), method->fn)(PS2_ADDR(self) + method->delta, x, y);
}
static __inline__ void panel_place(Panel *self, f32 x, f32 y) {
    const Method *method = &((const Method *)PS2_PTR(self->methods))[20];
    PS2_CALLFN(void, (s32, f32, f32), method->fn)(PS2_ADDR(self) + method->delta, x, y);
}
static __inline__ void panel_unknown_350(Panel *self) {
    const Method *method = &((const Method *)PS2_PTR(self->methods))[106];
    PS2_CALLFN(void, (s32), method->fn)(PS2_ADDR(self) + method->delta);
}

/* Sets up the four parts, the place and the size. */
extern "C" void av1_s9w12s3_00335a50(void *panel, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 x, f32 y, f32 width, f32 height) {
    Panel *self = (Panel *)panel;
    av1_s9w12s3_fn_0033f838(self->parts[0], a1, a5, 0, 1, 1);
    av1_s9w12s3_fn_0033f838(self->parts[1], a1, a3, 0, 1, 1);
    av1_s9w12s3_fn_0033f838(self->parts[2], a1, a4, 0, 1, 1);
    av1_s9w12s3_fn_0033f838(self->parts[3], a1, a2, 0, 1, 1);
    panel_place(self, x, y);
    panel_unknown_080(self, width, height);
    panel_unknown_350(self);
}
