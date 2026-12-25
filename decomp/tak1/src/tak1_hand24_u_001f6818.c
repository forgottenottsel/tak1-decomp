#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 pad00; u32 flags; u8 pad08[0x68]; f32 rate; u8 pad74[0x1c]; } Part;
typedef struct { u8 pad00[8]; s32 count; u8 pad0c[0x48]; s32 parts; } Parts;
typedef struct { u8 pad000[0x4a0]; Parts parts; } Model;
typedef struct {
    u8 pad00[0x94];
    s16 shown;      /* 0x94: number of parts to show */
    s16 pad96;
    s32 slow_part;  /* 0x98 */
    s16 shown_last; /* 0x9c */
    u8 pad9e[0xe];
    s32 model;      /* 0xac */
} Display;

#define PARTS(self) (&((Model *)PS2_PTR((self)->model))->parts)
#define PART(list, i) ((Part *)PS2_PTR((list)->parts))[i]

/* part flag: hidden */
extern const u32 av1_g_0042ac70;

typedef union { f32 f; u32 u; } FloatBits;
static __inline__ u32 exponent(const FloatBits *f) { return (f->u >> 23) & 0xff; }

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent((const FloatBits *)&den);
    if (e != 0) return !(exponent((const FloatBits *)&num) < e + 0x7f);
    return 1;
}

static __inline__ u32 part_flags(const Parts *parts, s32 i) {
    if (i >= 0 && i < parts->count) return PART(parts, i).flags;
    return 0;
}
static __inline__ void set_part_flags(const Parts *parts, s32 i, u32 flags) {
    if (i >= 0 && i < parts->count) PART(parts, i).flags = flags;
}
static __inline__ void set_part_time(const Parts *parts, s32 i, f32 time) {
    if (i >= 0 && i < parts->count && !division_overflows(1.0f, time)) PART(parts, i).rate = 1.0f / time;
}

static __inline__ s32 model_part_count(const Model *model) { return model->parts.count; }

/* Shows the first parts of the model and hides the rest when their number has changed. */
void func_001F6818(Display *self) {
    s32 i;
    if (!self->model) return;
    if (self->shown == self->shown_last) return;
    self->shown_last = self->shown;
    for (i = 1; i < self->shown; i++) {
        u32 flags = part_flags(PARTS(self), i);
        flags &= ~av1_g_0042ac70;
        set_part_flags(PARTS(self), i, flags);
        set_part_time(PARTS(self), i, 1.0f);
    }
    for (i = self->shown; i < model_part_count((const Model *)PS2_PTR(self->model)); i++) {
        set_part_flags(PARTS(self), i, part_flags(PARTS(self), i) | av1_g_0042ac70);
        if (i == self->slow_part) set_part_time(PARTS(self), i, 20.0f);
        else set_part_time(PARTS(self), i, 1.0f);
    }
}
