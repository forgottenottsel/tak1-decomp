#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0022a6e0(s32 console, const char *format, ...);
extern void av1_fn_0022a730(s32 console, const char *format, ...);
extern void av1_fn_0022a780(s32 console, const char *format, ...);
extern s32 av1_fn_0022aae0(s32 console, const char *name);
/* "Setting context '%s'." */
extern const char av1_g_0040e2e8[];
/* "Unknown context '%s'." */
extern const char av1_g_0040e300[];
/* "Global context." */
extern const char av1_g_004284a8[];
extern const char av1_g_004284b8[];

typedef struct { s32 items; s32 count; } List;
typedef struct { u8 pad00[8]; s32 contexts; s32 pad0c; s32 current; } Console;

static __inline__ const s32 *list_at(const List *list, s32 index) {
    if (index >= list->count) return NULL;
    return (const s32 *)PS2_PTR(list->items) + index;
}

/* Console command "context": with no name prints the current context, else switches to the named one. */
s32 func_0022C288(Console *self, s32 argc, const char *name) {
    (void)argc;
    if (name[0] == 0) {
        if (self->current == *list_at((const List *)PS2_PTR(self->contexts), 0)) av1_fn_0022a6e0(PS2_ADDR(self), av1_g_004284a8);
        else av1_fn_0022a6e0(PS2_ADDR(self), av1_g_004284b8, self->current);
        return 1;
    } else {
        s32 found = av1_fn_0022aae0(PS2_ADDR(self), name);
        if (found != 0) av1_fn_0022a780(PS2_ADDR(self), av1_g_0040e2e8, name);
        else av1_fn_0022a730(PS2_ADDR(self), av1_g_0040e300, name);
        return found;
    }
}
