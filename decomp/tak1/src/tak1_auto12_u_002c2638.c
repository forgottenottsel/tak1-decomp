#include "ps2_types.h"

typedef struct {
    u32 age;
    s32 key;
    s32 used;
    u8 pad0c[8];
    u8 *tex;
    u8 pad18[4];
} Slot_2c2638;

typedef struct {
    u32 n;
    u8 pad4[8];
    Slot_2c2638 *slots;
} Pool_2c2638;

Slot_2c2638 *func_002C2638(Pool_2c2638 *p, s32 key, s32 flag) {
    Slot_2c2638 *s = p->slots;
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
                if (!(*(u32 *)(s->tex + 8) & 0x1000)) {
                    continue;
                }
            } else {
                if (*(u32 *)(s->tex + 8) & 0x1000) {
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
