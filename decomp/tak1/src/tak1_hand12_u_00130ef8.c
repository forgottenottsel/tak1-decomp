#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00123770(s32 counters, const void *format, const void *a2, s32 level);
extern s32 av1_fn_003811d0(const void *a, const void *b);
extern s32 av1_fn_00385298(const void *a, const void *b);
extern u8 av1_g_00420b48[];
extern u8 av1_g_00420cf8[]; /* name of the levels whose yorbels are looked up */
extern u8 av1_g_00421c10[]; /* "-1", ends the table */
extern u8 av1_g_00421ef8[]; /* "worldYorbel" */
extern s32 av1_g_0042d780[][10];
extern s32 av1_gp_00421628;

typedef struct {
    s32 name;
    s32 id;
    u8 chapter;
    u8 kind;
    u8 pad_0a[0xe];
    s32 yorbels;
    u8 pad_1c[0xc];
} Level;

typedef struct {
    u8 pad_0000[0xa018];
    s32 level;
    u8 pad_a01c[9];
    u8 enabled;
    u8 pad_a026;
    u8 chapter;
} Picker;

/* Checks whether the picker's level can be chosen yet, and looks up how many yorbels each level has. */
void func_00130EF8(Picker *self) {
    s32 i;
    self->enabled = 0;
    for (i = 0; av1_fn_003811d0(PS2_PTR(av1_g_0042d780[i][0]), av1_g_00421c10) != 0; i++) {
        if (av1_fn_00385298(PS2_PTR(av1_g_0042d780[i][0]), av1_g_00420cf8) == 0) {
            av1_g_0042d780[i][6] = av1_fn_00123770(av1_gp_00421628 + 0x104, av1_g_00421ef8, av1_g_00420b48, av1_g_0042d780[i][1]);
        }
        if (av1_g_0042d780[i][1] == self->level && ((const Level *)(const void *)av1_g_0042d780[i])->chapter <= self->chapter && ((const Level *)(const void *)av1_g_0042d780[i])->kind < 4) self->enabled++;
    }
}
