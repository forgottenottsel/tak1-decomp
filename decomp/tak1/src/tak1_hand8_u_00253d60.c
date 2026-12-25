#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004374b0[];

typedef struct Manager_253d60 {
    s32 pad00[52];
    s32 users;       /* 0xd0 */
} Manager_253d60;

extern u8 av1_g_00437568[];
extern s32 av1_fn_0021d098(void *mem);
extern void av1_fn_0021f1c8(void *list, void *item);
extern void av1_fn_0021f390(void *list, void *item);
extern void av1_fn_00253ec8(void *user);
extern void av1_fn_0025abc8(s32 id, s32 force);
extern void av1_fn_002b25f0(void *self);

typedef struct Entry_253d60 {
    s32 pad00[2];
    s32 mem_a;       /* 0x08 */
    s32 mem_b;       /* 0x0c */
    s32 pad10[5];
} Entry_253d60;

typedef struct Bank_253d60 {
    s32 pad00[9];
    s32 id_count;    /* 0x24 */
    s32 pad28;
    s32 ids;         /* 0x2c */
    s32 extra;       /* 0x30 */
    s32 pad34[4];
    u32 count;       /* 0x44 */
    s32 entries;     /* 0x48 */
} Bank_253d60;

#define ENTRY(b, i) (((Entry_253d60 *)PS2_PTR((b)->entries))[i])

/* Unloads a bank: drops its ids, frees its entries, detaches its users, and unlinks it. */
void func_00253D60(Bank_253d60 *bank) {
    s32 i;
    s32 user;
    av1_fn_002b25f0(bank);
    for (i = 0; i < bank->id_count; i++) av1_fn_0025abc8(((u16 *)PS2_PTR(bank->ids))[i], 1);
    if (bank->entries != 0) {
        for (i = 0; (u32)i < bank->count; i++) {
            if (ENTRY(bank, i).mem_b != 0) {
                av1_fn_0021d098(PS2_PTR(ENTRY(bank, i).mem_b));
                ENTRY(bank, i).mem_b = 0;
            }
            if (ENTRY(bank, i).mem_a != 0) {
                av1_fn_0021d098(PS2_PTR(ENTRY(bank, i).mem_a));
                ENTRY(bank, i).mem_a = 0;
            }
        }
        av1_fn_0021d098(PS2_PTR(bank->entries));
    }
    user = ((Manager_253d60 *)(void *)av1_g_004374b0)->users;
    while (user != 0) {
        s32 cur = user;
        user = *(s32 *)PS2_PTR(cur);
        if (*(s32 *)PS2_PTR(cur + 20) == PS2_ADDR(bank)) av1_fn_00253ec8(PS2_PTR(cur));
    }
    av1_fn_0021d098(PS2_PTR(bank->ids));
    if (bank->extra != 0) av1_fn_0021d098(PS2_PTR(bank->extra));
    av1_fn_0021f1c8(av1_g_00437568 + 12, bank);
    av1_fn_0021f390(av1_g_00437568, bank);
}
