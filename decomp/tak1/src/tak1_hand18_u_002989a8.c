#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00298c38(s32 slots, s32 entry, s32 slot_count);
extern u32 av1_fn_00298c88(u16 flags);

/* One track of keys; its keys follow all the tracks of the part. */
typedef struct {
    u16 key_count;
    u8 pad_02[2];
    s32 keys;               /* 0x04 */
    u8 pad_08[8];
} Track;

typedef struct {
    u8 pad_00[0x10];
    u16 flags;              /* 0x10: which tracks there are */
    u8 pad_12[0x26];
    s32 tracks;             /* 0x38 */
} Part;

typedef struct {
    u8 pad_00[7];
    s8 kind;                /* 0x07 */
    u8 pad_08[2];
    u16 part_count;         /* 0x0a */
    s32 parts;              /* 0x0c */
    u8 pad_10[4];
} Entry;

/* Entries by name. */
typedef struct {
    u8 pad_00[2];
    u16 slot_count;         /* 0x02 */
    s32 slots;              /* 0x04 */
} Table;

typedef struct {
    u8 pad_00[6];
    u16 entry_count;        /* 0x06 */
    u8 pad_08[4];
    Table table;            /* 0x0c */
} Bank;

typedef struct {
    u8 pad_00[2];
    u16 flags;              /* 0x02 */
    s32 size;               /* 0x04 */
} __attribute__((packed)) FileHeader; /* not aligned */

#define PACKED_FILE 1
#define ENTRY(p) ((Entry *)PS2_PTR(p))
#define PART(p) ((Part *)PS2_PTR(p))
#define TRACK(p) ((Track *)PS2_PTR(p))

/* Turns a loaded animation bank into its memory form: finds where each entry, part and track starts
 * and files the entries. */
s32 func_002989A8(Bank *bank, FileHeader *header, s32 *out_bank, s32 *out_size) {
    Table *table = &bank->table;
    s32 at;
    s32 next;
    s32 i, j;
    u32 k;
    s32 keys;
#if !defined(__mips__)
    next = 0; /* retail leaves it unset; a bank starts with an entry of kind 1 */
#endif
    table->slots = PS2_ADDR(bank) + (s32)sizeof(Bank);
    at = table->slots + table->slot_count * 4;
    for (i = 0; i < bank->entry_count; i++) {
        if (ENTRY(at)->kind == 1) {
            if (ENTRY(at)->part_count == 0) {
                next = at + (s32)sizeof(Entry);
            } else {
                s32 part = at + (s32)sizeof(Entry);
                s32 track;
                ENTRY(at)->parts = part;
                track = part + ENTRY(at)->part_count * (s32)sizeof(Part);
                for (j = 0; j < ENTRY(at)->part_count; j++) {
                    u32 track_count;
                    PART(part)->tracks = track;
                    track_count = av1_fn_00298c88(PART(part)->flags);
                    keys = track + (s32)track_count * (s32)sizeof(Track);
                    for (k = 0; k < track_count; k++) {
                        TRACK(track)->keys = keys;
                        keys += TRACK(track)->key_count * 4;
                        track += (s32)sizeof(Track);
                    }
                    part += (s32)sizeof(Part);
                    track = keys;
                }
                next = keys;
            }
        }
        av1_fn_00298c38(table->slots, at, table->slot_count);
        at = (s32)((u32)(next + 3) & ~3U);
    }
    header->flags &= ~PACKED_FILE;
    *out_bank = PS2_ADDR(bank);
    *out_size = header->size;
    return 1;
}
