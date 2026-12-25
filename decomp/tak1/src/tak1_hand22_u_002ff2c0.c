#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xc8]; s32 owner; } Script;

extern s32 av1_g_00444350[];        /* name of the current font */
extern const char av1_g_0042b160[]; /* font for this message */
extern s32 av1_fn_002be098(void *script, s32 stack);
extern s32 av1_fn_002be150(void *script, s32 stack, u8 *owned);
extern void av1_fn_0038131c(char *to, const char *from); /* strcpy */
extern s32 av1_fn_002c43c0(s32 *name, const char *text);
extern s32 av1_fn_00381438(const char *text); /* strlen */
extern void av1_fn_002dcb50(s32 object, s32 first, s32 middle, s32 last, u16 id, s32 a5, u16 flags);
extern void av1_fn_002dcb08(s32 object, s32 middle, s32 last, u16 id, s32 a4, u16 flags);
extern void av1_fn_00383290(s32 memory); /* free */

static __inline__ void set_font(const char *name) { av1_fn_002c43c0(av1_g_00444350, name); }

/* Script function: hands three texts to the object, in another font. The first one only if it is not empty. */
void func_002FF2C0(Script *script, s32 stack) {
    u8 owned[3];
    char font[256];
    s32 id = av1_fn_002be098(script, stack);
    s32 last = av1_fn_002be150(script, stack, &owned[0]);
    s32 middle = av1_fn_002be150(script, stack, &owned[1]);
    s32 first = av1_fn_002be150(script, stack, &owned[2]);
    s32 object = script->owner;

    av1_fn_0038131c(font, (const char *)PS2_PTR(av1_g_00444350[0]));
    set_font(av1_g_0042b160);
    if (first != 0 && av1_fn_00381438((const char *)PS2_PTR(first)) != 0) {
        av1_fn_002dcb50(object, first, middle, last, id, 0, 0xffff);
    } else {
        av1_fn_002dcb08(object, middle, last, id, 0, 0xffff);
    }
    set_font(font);
    if (owned[0]) av1_fn_00383290(last);
    if (owned[1]) av1_fn_00383290(middle);
    if (owned[2]) av1_fn_00383290(first);
}
