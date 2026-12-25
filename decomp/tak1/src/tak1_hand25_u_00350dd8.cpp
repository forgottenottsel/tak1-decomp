#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern u8 av1_g_00419c58[]; /* message text */
extern u8 av1_g_00419f40[]; /* method table of the part at 0x30 */
extern u8 av1_g_00419f80[]; /* method table */
extern void *av1_fn_00350cd0(void *self, const char *name);
extern void *av1_fn_00364a78(void *part, s32 id, ps2_u128 position, f32 radius);
extern void av1_fn_002174f0(const char *format, ...);
}

struct Source {
    u8 pad00[0x28];
    s32 vtable;       /* 0x28 */
    u8 pad2c[4];
    u8 body[4];       /* 0x30 */
    s32 body_vtable;  /* 0x34 */
    u8 pad38[0x28];
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6c;
    s32 unk70;        /* milliseconds */
    s32 unk74;        /* milliseconds */
    s32 unk78;
    bool both_set() const { return unk70 && unk74; }
};

/* Constructor. The two times come in seconds; a message appears when both are set. */
extern "C" Source *func_00350DD8(Source *self, s32 id, const char *name, ps2_u128 position, s32 first_seconds, s32 second_seconds, f32 radius, f32 unk60, f32 unk64, f32 unk68, f32 unk6c) {
    av1_fn_00350cd0(self, name);
    av1_fn_00364a78(self->body, id, position, radius);
    self->body_vtable = PS2_ADDR(av1_g_00419f40);
    self->vtable = PS2_ADDR(av1_g_00419f80);
    self->unk60 = unk60;
    self->unk64 = unk64;
    self->unk68 = unk68;
    self->unk6c = unk6c;
    self->unk70 = first_seconds * 1000;
    self->unk74 = second_seconds * 1000;
    if (self->both_set()) {
        av1_fn_002174f0((const char *)av1_g_00419c58, name, self->unk70, self->unk74);
    }
    self->unk78 = 0;
    return self;
}
