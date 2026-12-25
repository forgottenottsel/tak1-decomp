#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a class's table of functions: what to add to the object, and the function. */
typedef struct {
    s16 offset;
    s16 pad2;
    u32 call;
} Method;

typedef struct {
    u8 pad00[0x20];
    s32 methods; /* 0x20 */
} Shape;

#define DISTANCE 25

extern void *av1_fn_00352408(void *finder, void *points); /* the first point */
extern void *av1_fn_00352458(void *finder, void *point);  /* the next one */
extern void *av1_fn_00352488(void *finder, void *point);  /* that one, or the first after it that counts */
extern ps2_u128 av1_fn_00352b68(void *point);             /* where it is */
extern s32 av1_fn_003528d0(void *finder, void *point, f32 distance, void *other, f32 other_distance);

/* Finds the point that is best for a shape; 0 when that is not better than the one there is. */
void *func_00352788(void *finder, Shape *shape, void *points, void *present) {
    void *best = 0;
    void *point;
    f32 best_distance = 0.0f;
    f32 distance;

    for (point = av1_fn_00352488(finder, av1_fn_00352408(finder, points)); point; point = av1_fn_00352488(finder, av1_fn_00352458(finder, point))) {
        Method *method = &((Method *)PS2_PTR(shape->methods))[DISTANCE];

        distance = PS2_CALLFN(f32, (void *, ps2_u128), method->call)((u8 *)shape + method->offset, av1_fn_00352b68(point));
        if (av1_fn_003528d0(finder, point, distance, best, best_distance)) {
            best_distance = distance;
            best = point;
        }
    }
    if (present) {
        Method *method = &((Method *)PS2_PTR(shape->methods))[DISTANCE];

        distance = PS2_CALLFN(f32, (void *, ps2_u128), method->call)((u8 *)shape + method->offset, av1_fn_00352b68(av1_fn_00352488(finder, present)));
        if (!av1_fn_003528d0(finder, best, best_distance, present, distance)) best = 0;
    }
    return best;
}
