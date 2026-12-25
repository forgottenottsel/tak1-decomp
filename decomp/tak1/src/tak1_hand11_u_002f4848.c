#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s16 this_offset;
    s16 unk2;
    s32 call;
} Method;

typedef struct {
    s32 unk0;
    s32 vtable;
} Source;

typedef struct {
    u8 unk0[0x14];
    s32 table;
    s32 active_count;
    s32 name_count;
    s32 slot_of_name;
    s32 name_of_slot;
} PairTable;

#define S32S(p) ((s32 *)PS2_PTR(p))

static __inline__ s32 name_at(s32 table, s32 index) {
    const Method *get = (const Method *)PS2_PTR(((Source *)PS2_PTR(table))->vtable) + 1;
    return PS2_CALLFN(s32, (s32, s32), get->call)(table + get->this_offset, index);
}

/* Splits a pair number into its two names; row n of the triangle holds the pairs (n, n) .. (n, last). */
s32 func_002F4848(PairTable *self, s32 pair, s32 *first, s32 *second) {
    if (self->table && pair >= 0) {
        s32 row = 0;
        if (row < self->active_count) {
            s32 column = self->name_count;
            while (pair >= column) {
                row++;
                if (row >= self->active_count) return 0;
                column += self->name_count - row;
            }
            if (row < self->active_count) {
                column = pair + self->name_count - column;
                *first = name_at(self->table, S32S(self->name_of_slot)[row]);
                *second = name_at(self->table, S32S(self->name_of_slot)[column]);
                return 1;
            }
        }
    }
    return 0;
}
