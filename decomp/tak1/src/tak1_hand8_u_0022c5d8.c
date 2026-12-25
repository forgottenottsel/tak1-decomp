#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const char av1_g_00428500[]; /* "Contexts:" */
extern const char av1_g_00428510[]; /* "    %s %s" */
extern const char av1_g_00428520[]; /* mark of the current context */
extern const char av1_g_00428530[]; /* mark of the others */
extern const char av1_g_00428538[]; /* "done." */
extern void av1_fn_0022a6e0(void *self, const char *fmt, ...);

typedef struct { s32 items; s32 count; } Array;
typedef struct {
    u8 pad_00[8];
    s32 contexts; /* 0x08: Array of names */
    u8 pad_0c[4];
    s32 current;  /* 0x10 */
} Console;

static __inline__ s32 array_count(const Array *array) { return array->count; }

/* Element i; a negative index means the last one. */
static __inline__ s32 *array_at(const Array *array, s32 i) {
    if (i < 0) {
        i = array_count(array) - 1;
    } else if (i >= array_count(array)) {
        return 0;
    }
    return (s32 *)PS2_PTR(array->items) + i;
}

/* Console command: list the contexts and mark the current one. */
s32 func_0022C5D8(Console *self) {
    s32 i;
    av1_fn_0022a6e0(self, av1_g_00428500);
    for (i = 0; i < array_count((const Array *)PS2_PTR(self->contexts)); i++) {
        const char *format = av1_g_00428510;
        s32 name = *array_at((const Array *)PS2_PTR(self->contexts), i);
        const char *mark = *array_at((const Array *)PS2_PTR(self->contexts), i) == self->current ? av1_g_00428520 : av1_g_00428530;
        av1_fn_0022a6e0(self, format, name, mark);
    }
    av1_fn_0022a6e0(self, av1_g_00428538);
    return 1;
}
