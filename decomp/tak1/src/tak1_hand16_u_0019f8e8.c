#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x0, z0, x1, z1; } Rect;
typedef struct {
    u8 pad00[0x60];
    f32 x0;            /* 0x60 */
    u8 pad64[4];
    f32 z0;            /* 0x68 */
    f32 x1;            /* 0x6c */
    u8 pad70[4];
    f32 z1;            /* 0x74 */
} Bounds;
typedef struct { s16 delta; s16 index; s32 code; } Virtual;
typedef struct { u8 pad00[0x78]; Virtual sound; } PartTable;
typedef struct {
    u8 pad000[0xa4];
    s32 bounds;        /* 0x0a4 */
    u8 pad0a8[0x148];
    s32 part;          /* 0x1f0: an object that starts with its vtable */
    u8 pad1f4[0x2b9];
    u8 is_active;      /* 0x4ad */
} Actor;

extern void av1_fn_0023e978(s32 sound, s32 volume);

static __inline__ void set_rect(Rect *r, const Bounds *b) {
    r->x0 = b->x0;
    r->z0 = b->z0;
    r->x1 = b->x1;
    r->z1 = b->z1;
}
static __inline__ s32 overlaps(const Rect *a, const Rect *b) {
    s32 hit = 0;
    if (a->x0 <= b->x1 && b->x0 <= a->x1 && b->z0 <= a->z1 && a->z0 <= b->z1) hit = 1;
    return hit;
}
static __inline__ s32 part_sound(s32 *part) {
    const Virtual *v = &((const PartTable *)PS2_PTR(*part))->sound;
    return PS2_CALLFN(s32, (void *), v->code)((u8 *)part + v->delta);
}

/* Plays the object's sound while it is active and inside the given area. */
void func_0019F8E8(Actor *self, const Rect *area) {
    if (self->is_active) {
        Rect own;
        u8 is_inside;
        set_rect(&own, (const Bounds *)PS2_PTR(self->bounds));
        is_inside = overlaps(&own, area);
        if (is_inside) av1_fn_0023e978(part_sound(&self->part), 4);
    }
}
