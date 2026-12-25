#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 radius;   /* 0x00: how far its influence reaches */
    f32 strength; /* 0x04 */
    u8 pad08[0xc];
    s32 shape;    /* 0x14 */
    u8 pad18[0xc];
} Influence;

typedef struct { s32 items; s32 count; } InfluenceList;
typedef struct { u8 pad000[0x1f8]; InfluenceList influences; } Field;

enum { SHAPE_LINE, SHAPE_ARC };

extern const f32 av1_g_0042b848; /* a quarter turn */
extern f32 av1_fn_00281e88(void *self, const void *line, f32 x, f32 z);
extern f32 av1_fn_00281fc8(void *self, const void *arc, f32 x, f32 z);

/* From the VU0 micro program at 0x88. */
static __inline__ f32 sine(f32 a) { f32 r; PS2_VU0J_MICRO1(r, 0x88, a); return r; }
static __inline__ s32 list_count(const InfluenceList *list) { return list->count; }
static __inline__ const Influence *list_item(const InfluenceList *list, s32 i) { return (const Influence *)PS2_PTR(list->items) + i; }

/* The average influence at (x, z) of the lines and arcs near it; each falls off like a sine. */
f32 func_002821F0(Field *self, f32 x, f32 z) {
    f32 sum = 0.0f;
    s32 near = 0;
    s32 i;
    for (i = 0; i < list_count(&self->influences); i++) {
        const Influence *item = list_item(&self->influences, i);
        f32 amount; /* first the distance, then how far inside, as an angle */
        switch (item->shape) {
        case SHAPE_LINE:
            amount = av1_fn_00281e88(self, item, x, z);
            break;
        case SHAPE_ARC:
            amount = av1_fn_00281fc8(self, item, x, z);
            break;
#if !defined(__mips__)
        default: amount = item->radius; break;
#endif
        }
        if (amount < item->radius) {
            amount = (item->radius - amount) / item->radius;
            amount *= av1_g_0042b848;
            near++;
            sum += sine(amount) * item->strength;
        }
    }
    if (near == 0) return 0.0f;
    return sum / (f32)near;
}
