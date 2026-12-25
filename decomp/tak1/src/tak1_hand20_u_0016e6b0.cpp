#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

typedef struct { u8 pad00[0xd0]; char name[1]; } Script;
typedef struct { u8 pad000[0x16c]; s32 flags; } Object;
typedef struct { s32 count; s32 items; } ObjectArray;

extern s32 av1_g_004283ac;           /* the error log */
extern s32 av1_gp_00423ec8;          /* words in use by scripts */
extern const char av1_g_00423308[];  /* "%s%d" */
extern const char av1_g_003f94a8[];
extern void av1_fn_0021d348(s32 memory);
extern void av1_fn_0022a730(s32 log, const char *format, ...);
extern void av1_fn_002bdf98(const void *script, s32 index, s32 value);
extern s32 av1_fn_002be150(const void *script, s32 index, u8 *must_free);
extern s32 av1_fn_002fed30(const char *name);
extern s32 av1_fn_003821d0(char *out, const char *format, ...);

#define OBJECT_FLAG_IN_ARRAY 0x20000

/* Script command: all objects called <prefix>1, <prefix>2 and so on, as an array. */
void func_0016E6B0(const Script *script, s32 index) {
    u8 must_free;
    s32 prefix = av1_fn_002be150(script, index, &must_free);
    char name[256];
    s32 count = 0;
    s32 address, i;
    ObjectArray *array;

    for (;;) {
        av1_fn_003821d0(name, av1_g_00423308, prefix, count + 1);
        if (!av1_fn_002fed30(name)) break;
        count++;
    }
    if (count == 0) av1_fn_0022a730(av1_g_004283ac, av1_g_003f94a8, script->name, prefix);

    address = PS2_ADDR(PS2_NEW ObjectArray);
    array = (ObjectArray *)PS2_PTR(address);
    array->count = count;
    array->items = PS2_ADDR(PS2_NEW s32[count]);
    av1_gp_00423ec8 += 1 + count;
    for (i = 0; i < array->count; i++) {
        s32 found;
        av1_fn_003821d0(name, av1_g_00423308, prefix, i + 1);
        found = av1_fn_002fed30(name);
        ((s32 *)PS2_PTR(array->items))[i] = found;
        ((Object *)PS2_PTR(found))->flags |= OBJECT_FLAG_IN_ARRAY;
    }
    av1_fn_002bdf98(script, index, address);
    if (must_free && prefix != 0) av1_fn_0021d348(prefix);
}

}
