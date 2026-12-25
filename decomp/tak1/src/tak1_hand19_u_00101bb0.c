#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 item; /* 0x0 */
    s32 kind; /* 0x4 */
} Need;

typedef struct {
    u8 pad00[0x18];
    Need needs[8]; /* 0x18 */
} Trigger;

typedef struct {
    u8 pad00[0x64];
    s32 current; /* 0x64 */
} Listener;

enum { NEEDS = 8, NEED_NONE = 0, NEED_ITEM = 3 };

#define CURRENT(self) ((const Trigger *)PS2_PTR((self)->current))

extern s32 av1_fn_001c2978(s32 player, s32 item); /* does the player have the item? */

/* Does the player have every item the current trigger asks for? */
ps2_bool8 func_00101BB0(register Listener *self, s32 player, s32 trigger) {
    ps2_bool8 has_all = PS2_BOOL8_TRUE;
    s32 i;
    (void)trigger;
    for (i = 0; i < NEEDS; i++) {
        if (CURRENT(self)->needs[i].kind == NEED_NONE) break;
        if (CURRENT(self)->needs[i].kind == NEED_ITEM && !av1_fn_001c2978(player, CURRENT(self)->needs[i].item)) {
            has_all = PS2_BOOL8_FALSE;
            break;
        }
    }
    return has_all;
}
