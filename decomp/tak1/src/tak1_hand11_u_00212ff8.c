#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* From libgcc2.c of GCC 2.95 (find_exception_handler); see THIRD_PARTY_NOTICES.md. */
typedef struct { u32 start_region; u32 end_region; s32 exception_handler; s32 match_info; } ExceptionTable;
typedef struct { s16 runtime_id; s16 version; s32 language; ExceptionTable table[1]; } ExceptionDescriptor;
typedef struct { s32 match_function; } EhInfo;

s32 func_00212FF8(u32 pc, ExceptionDescriptor *table, EhInfo *eh_info, s32 rethrow, s32 *cleanup) {
    s32 retval = 0;

    *cleanup = 1;
    if (table) {
        s32 pos = 0;
        ExceptionTable *tab = &table->table[0];

        if (rethrow) {
            /* pc is the table entry of the region to rethrow out of; the next entry is another region. */
            pos = (ExceptionTable *)PS2_PTR(pc) - tab;
            pc = ((ExceptionTable *)PS2_PTR(pc))->end_region - 1;
            if (tab[pos].start_region != 0xffffffffU) pos++;
        } else {
            pc--;
        }
        for (; tab[pos].start_region != 0xffffffffU; pos++) {
            if (tab[pos].start_region <= pc && tab[pos].end_region > pc) {
                if (tab[pos].match_info) {
                    s32 matcher = eh_info->match_function;
                    if (matcher) {
                        s32 ret = PS2_CALLFN(s32, (s32, s32, s32), matcher)(PS2_ADDR(eh_info), tab[pos].match_info, PS2_ADDR(table));
                        if (ret) {
                            if (!retval) retval = tab[pos].exception_handler;
                            *cleanup = 0;
                            break;
                        }
                    }
                } else {
                    if (!retval) retval = tab[pos].exception_handler;
                }
            }
        }
    }
    return retval;
}
