#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9c4[];
extern f32 av1_g_003e5a60[][2]; /* shake direction (x, y) per kind */
extern void av1_fn_00271318(void *);
extern void av1_fn_0024e9c8(s32, s32);

typedef struct {
    s32 kind;
    f32 end;
    f32 fade_start;
    f32 strength;
    s32 source;
} Shake;

typedef struct {
    Shake item[4];
    s32 count;
} ShakeList;

/* Drop expired shakes, update the strength of the rest, and send the strongest one's offset to the display. */
void func_00271140(ShakeList *list) {
    f32 now = av1_g_0043f9c4[0];
    s32 i;
    for (i = 0; i < list->count; i++) {
        if (list->item[i].end <= now) {
            list->item[i].kind = 3;
            av1_fn_00271318(list);
            list->count--;
        }
    }
    for (i = 0; i < list->count; i++) {
        Shake *s = &list->item[i];
        if (s->source != 0) {
            s->strength = *(f32 *)PS2_PTR(s->source);
        } else {
            f32 t;
            if (s->fade_start < now) t = (now - s->fade_start) / (s->end - s->fade_start);
            else t = 0.0f;
            s->strength = 1.0f - t;
        }
    }
    if (list->count > 0) {
        f32 k = list->item[0].strength;
        av1_fn_0024e9c8((s32)(av1_g_003e5a60[list->item[0].kind][0] * k), (s32)(av1_g_003e5a60[list->item[0].kind][1] * k));
    } else {
        av1_fn_0024e9c8(0, 0);
    }
}
