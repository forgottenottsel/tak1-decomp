#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042a028; /* table of variables */
extern const char av1_g_004291a8[]; /* "var" */
extern u8 av1_g_0040ff90[];
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_002c59d0(s32 table, const char *name, s32 a);
extern void av1_fn_002c5a80(s32 table, s32 entry);
extern s32 av1_fn_002c5a90(s32 entry);
extern void av1_fn_002c5b28(s32 entry, const char *name, const char *kind);

typedef struct {
    u8 pad000[0x18];
    s32 methods; /* 0x018 */
    u8 pad01c[8];
    u8 value[0xf0]; /* 0x024 */
} Variable_282368;

static __inline__ s32 new_variable_282368(void) {
    s32 entry = av1_fn_0021d158(sizeof(Variable_282368));
    av1_fn_002c5a90(entry);
    ((Variable_282368 *)PS2_PTR(entry))->methods = PS2_ADDR(av1_g_0040ff90);
    return entry;
}

/* The named variable, added to the table when it is not there yet. */
static __inline__ s32 find_variable_282368(s32 table, const char *name, const char *kind) {
    s32 entry = av1_fn_002c59d0(table, name, 0xf0);
    if (entry == 0) {
        entry = new_variable_282368();
        av1_fn_002c5b28(entry, name, kind);
        av1_fn_002c5a80(table, entry);
    }
    return entry + 0x24;
}

/* Points `ref` at the value of the variable called `name`. */
s32 func_00282368(s32 ref, const char *name) {
    *(s32 *)PS2_PTR(ref) = find_variable_282368(av1_g_0042a028, name, av1_g_004291a8);
    return ref;
}
