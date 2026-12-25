#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00380ef8(char *dst, const char *src);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern const char av1_g_0042af30[]; /* "%-*s" */
extern const char av1_g_0042af70[]; /* " database" */
extern const char av1_g_0042af80[];
extern const char av1_g_0042af90[]; /* " dynamic " */
extern const char av1_g_0042afa0[]; /* " static  " */
extern const char av1_g_0042afb0[]; /* " explicit" */
extern const char av1_g_0042afc0[]; /* " implicit" */

#define COLUMN_WIDTH 10

typedef struct {
    s32 name;
    s32 kind;
    u8 is_dynamic;
    u8 is_explicit;
} Entry;

typedef struct {
    s32 count;
    s32 pad_04;
    s32 pad_08;
    s32 entries;
    s32 name_width;
} Table;

#define ENTRY(table, i) (&((Entry *)PS2_PTR((table)->entries))[i])

/* Describes one table entry as text columns, as many as fit into size characters. */
char *func_002F5370(Table *table, s32 index, char *out, s32 size) {
    s32 room;

    out[0] = 0;
    if (table->entries != 0 && index >= 0 && index < table->count) {
        room = size - table->name_width - 1;
        if (room >= 0) {
            av1_fn_003821d0(out, av1_g_0042af30, table->name_width, ENTRY(table, index)->name);
            room -= COLUMN_WIDTH;
            if (room >= 0) {
                if (ENTRY(table, index)->kind == 0) {
                    av1_fn_00380ef8(out, av1_g_0042af70);
                } else {
                    av1_fn_00380ef8(out, av1_g_0042af80);
                }
                room -= COLUMN_WIDTH;
                if (room >= 0) {
                    if (ENTRY(table, index)->is_dynamic) {
                        av1_fn_00380ef8(out, av1_g_0042af90);
                    } else {
                        av1_fn_00380ef8(out, av1_g_0042afa0);
                    }
                    room -= COLUMN_WIDTH;
                    if (room >= 0) {
                        if (ENTRY(table, index)->is_explicit) {
                            av1_fn_00380ef8(out, av1_g_0042afb0);
                        } else {
                            av1_fn_00380ef8(out, av1_g_0042afc0);
                        }
                    }
                }
            }
        }
    }
    return out;
}
