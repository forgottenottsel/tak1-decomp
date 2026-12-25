#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Ent_2a2808 { s32 name; u16 a; u16 b; } Ent_2a2808;
typedef struct Vec_2a2808 { s32 data; s32 size; } Vec_2a2808;

extern s32 av1_fn_00385298(s32 a, s32 b);

/* Element i (negative: the last one), or 0 when i is past the end. */
static __inline__ Ent_2a2808 *vec_at(Vec_2a2808 *v, s32 i) {
    if (i < 0) {
        i = v->size - 1;
    } else if (!(i < v->size)) {
        return 0;
    }
    return (Ent_2a2808 *)PS2_PTR(v->data + (i << 3));
}

/* Binary search of a name-sorted table: on a hit stores the two values and returns 1. */
s32 func_002A2808(s32 key, s32 *a, s32 *b, Vec_2a2808 *v, s32 n) {
    s32 step;
    s32 i;
    if (v->size == 0) return 0;
    step = n >> 1;
    i = n / 2 - 1;
    while (step > 0) {
        s32 c = i < v->size ? av1_fn_00385298(key, vec_at(v, i)->name) : -1;
        if (c == 0) {
            *a = vec_at(v, i)->a;
            *b = vec_at(v, i)->b;
            return 1;
        }
        step >>= 1;
        if (c < 0) {
            i -= step;
        } else {
            i += step;
        }
    }
    return 0;
}
