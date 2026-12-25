#include "ps2_types.h"

extern s32 av1_fn_001c4338(u8 *o, s32 i, s32 mask);
extern s32 av1_fn_00385298(const s8 *s1, const s8 *s2);
extern u32 av1_fn_002dcd88(u8 *a0, u8 *a1, u8 *a2);
extern u8 av1_g_00420b48[];
extern u8 av1_g_004258e0[];
extern void av1_fn_001bea38(u8 *a0, f32 f12);
extern void av1_fn_001c4f00(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_002881e0(u8 *a0, u8 *a1, s32 a2);
extern void av1_fn_002dd0b8(u8 *a0, u8 a1, s32 a2);

typedef struct Entry {
    u32 flags;
    u32 pad;
    s8 name[0xc8];
} Entry;

typedef struct Slot {
    u32 count;
    u32 mask;
    u32 max_count;
} Slot;

typedef struct Inv {
    u32 pad0;
    s32 last_id;
    u32 pad8;
    u32 padc;
    f32 timer1;
    f32 timer2;
    Slot slots[40];
} Inv;

s32 func_001C44F0(u8 *self, s32 id, s32 mask, s32 delta) {
    u8 idx_buf;
    Entry *entries;
    Inv *inv = (Inv *)self;

    if (id == 0x10) {
        if (av1_fn_002dcd88(*(u8 **)(self + 0x380), av1_g_004258e0, &idx_buf) != 0) {
            av1_fn_002dd0b8(*(u8 **)(self + 0x380), idx_buf, 1);
        }
    }
    if (id == 6) {
        av1_fn_001bea38(*(u8 **)(self + 0x380), 0.05f);
    }

    entries = *(Entry **)(self + 0x30c);
    if ((entries[id].flags & 0x4000) != 0) {
        if (inv->slots[id].count >= inv->slots[id].max_count) {
            return 0;
        }
    }

    if (av1_fn_00385298((*(Entry **)(self + 0x30c))[id].name, (const s8 *)av1_g_00420b48) != 0) {
        av1_fn_002881e0((u8 *)(*(Entry **)(self + 0x30c))[id].name, *(u8 **)(self + 0x380), 0);
    }

    inv->slots[id].count += (u32)delta;
    if (((*(Entry **)(self + 0x30c))[id].flags & 0x4000) != 0) {
        if (inv->slots[id].count >= inv->slots[id].max_count) {
            inv->slots[id].count = inv->slots[id].max_count;
        }
    }

    inv->slots[id].mask |= (u32)mask;

    if (__extension__ ({ u64 _f = (*(Entry **)(self + 0x30c))[id].flags; (_f >> 5) & 1; }) != 0) { inv->last_id = id; inv->timer1 = 3.0f; }

    if (((*(Entry **)(self + 0x30c))[id].flags & 0x400) != 0) {
        if (((*(Entry **)(self + 0x30c))[id].flags & 0x200) != 0) {
            av1_fn_001c4f00(self, id, mask, 0);
        }
        if (((*(Entry **)(self + 0x30c))[id].flags & 1) != 0) {
            av1_fn_001c4338(self, id, mask);
        }
        if (id == 0x28) {
            *((f32 *)(*(u8 **)(self + 0x380) + 0x2a0)) = 10.0f;
        }
    }

    if (((*(Entry **)(self + 0x30c))[id].flags & 0x800) != 0) {
        inv->timer2 = 5.0f;
        *((f32 *)(*(u8 **)(self + 0x380) + 0x2a0)) = 5.0f;
    }

    return 1;
}
