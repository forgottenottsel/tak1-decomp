#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u32 age;
    s32 key;
    s32 used;
    u8 pad0c[8];
    s32 tex; /* u8 * */
    u8 pad18[4];
} Slot_2c2638;

typedef struct {
    u32 n;
    u8 pad4[8];
    s32 slots; /* Slot_2c2638 * */
} Pool_2c2638;

Slot_2c2638 *func_002C2638(Pool_2c2638 *p, s32 key, s32 flag) {
    Slot_2c2638 *s = (Slot_2c2638 *)PS2_PTR(p->slots);
    u32 best = 0xffffffffU;
    Slot_2c2638 *res = 0;
    u32 i;
    for (i = 0; i < p->n; i++, s++) {
        if (s->used == 0) {
            continue;
        }
        if (s->key == key) {
            continue;
        }
        if (s->age > best) {
            continue;
        }
        if (s->tex != 0) {
            if (flag) {
                if (!(*(u32 *)(((u8 *)PS2_PTR(s->tex)) + 8) & 0x1000)) {
                    continue;
                }
            } else {
                if (*(u32 *)(((u8 *)PS2_PTR(s->tex)) + 8) & 0x1000) {
                    continue;
                }
            }
        } else if (flag) {
            continue;
        }
        best = s->age;
        res = s;
    }
    if (res) {
        res->key = key;
    }
    return res;
}
