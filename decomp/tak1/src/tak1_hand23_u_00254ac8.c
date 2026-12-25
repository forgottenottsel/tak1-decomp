/* Sound bank: releases the loaded sound lists. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define LIST_COUNT 3

typedef struct { u8 pad00[4]; u16 first_sound; u8 pad06[6]; u16 second_sound; u8 pad0e[10]; } Entry;
typedef struct {
    s32 entries[LIST_COUNT]; /* 0x00: address of each list */
    s32 count[LIST_COUNT];   /* 0x0c */
} Lists;

extern u8 av1_g_00437548[]; /* the sound lists */
extern void av1_fn_0025abc8(u16 id, s32 force); /* releases a sound */
extern void av1_fn_0021d098(s32 memory);        /* frees memory */

#define LISTS ((Lists *)av1_g_00437548)
#define ENTRY(list, i) (&((Entry *)PS2_PTR(LISTS->entries[list]))[i])

/* Releases every sound of the three lists, then frees the lists. */
void func_00254AC8(void) {
    s32 list;
    s32 i;

    for (list = 0; list < LIST_COUNT; list++) {
        if (LISTS->entries[list] == 0) continue;
        for (i = 0; i < LISTS->count[list]; i++) {
            if (ENTRY(list, i)->first_sound != 0) av1_fn_0025abc8(ENTRY(list, i)->first_sound, 0);
            if (ENTRY(list, i)->second_sound != 0) av1_fn_0025abc8(ENTRY(list, i)->second_sound, 0);
        }
        av1_fn_0021d098(LISTS->entries[list]);
        LISTS->entries[list] = 0;
        LISTS->count[list] = 0;
    }
}
