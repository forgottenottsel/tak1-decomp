#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_00390218(void);
extern s32 av1_fn_00390260(void);
struct Pool38DB78 { s32 next_id; s32 items; s32 count; };
void *func_0038DB78(struct Pool38DB78 *p) {
    s32 i;
    u8 *it;
    av1_fn_00390218();
    i = 0;
    it = (u8 *)PS2_PTR(p->items);
    if (p->count > 0) {
        do {
            if ((*(u32 *)(it + 0x10) & 1) == 0) {
                s32 id;
                *(u32 *)(it + 0x10) = ((u32)i << 16) | 5;
                if (++p->next_id == 1) { p->next_id++; id = 1; } else { id = p->next_id; }
                *(void **)(it + 0x14) = it;
                *( s32 *)(it + 0x18) = id;
                av1_fn_00390260();
                return it;
            }
            i++;
            it += 0x40;
        } while (i < p->count);
    }
    av1_fn_00390260();
    return 0;
}
