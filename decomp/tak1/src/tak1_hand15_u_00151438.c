#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_fn_0014fc98(const void *self, const void *model, s32 kind); /* finds which part a hit belongs to */
extern s32 av1_fn_002dd198(void *model, s32 part); /* hides a part */
extern s32 av1_fn_002dd218(void *model, s32 part); /* shows a part */

typedef struct {
    u8 pad_0000[0x58];
    u32 flags;
} Kind;

typedef struct {
    s32 kind;
} Weapon;

/* Shows or hides the part of a model that belongs to a weapon; gives its number back when asked. */
void func_00151438(const Weapon *self, void *model, s32 kind, u8 *part_out) {
    u8 part = av1_fn_0014fc98(self, model, kind);
    if (part_out) *part_out = part;
    if (((const Kind *)PS2_PTR(self->kind))->flags & 4) {
        (void)av1_fn_002dd218(model, part);
    } else {
        (void)av1_fn_002dd198(model, part);
    }
}
