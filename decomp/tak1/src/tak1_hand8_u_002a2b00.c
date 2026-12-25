#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021f1c8(s32 list, s32 node);
extern void av1_fn_0021f390(s32 list, s32 node);
extern s32 av1_fn_002a2980(s32 owner);
extern void av1_fn_002a73b0(s32 effect);
extern void func_002A2B00(s32 owner);

typedef struct {
    s32 pad_00[8];
    struct { s32 head; s32 pad[3]; } a[3];   /* 0x20: live effects per owner slot */
    struct { s32 head; s32 pad[3]; } b[3];   /* 0x50 */
    s32 pad_80[23];
    s32 free_list;                           /* 0xdc */
    s32 pad_e0[2];
    s32 used_list;                           /* 0xe8 */
    s32 pad_ec[10];
    s32 owners[3];                           /* 0x114 */
} EffectPools;
extern u8 av1_g_00440d10[];
#define POOLS ((EffectPools *)(void *)av1_g_00440d10)

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))

/* Stops every effect of a list that belongs to `slot`. */
static __inline__ void stop_all(s32 effect, s32 slot) {
    while (effect != 0) {
        s32 cur = effect;
        effect = S32AT(cur, 0xc0);
        if (S32AT(cur, 8) == slot) av1_fn_002a73b0(cur);
    }
}

/* Stops all effects of `owner` and frees its queued ones; without an owner, those of every owner. */
void func_002A2B00(s32 owner) {
    if (owner != 0) {
        s32 slot = av1_fn_002a2980(owner);
        if (slot != 3) {
            s32 node;
            stop_all(POOLS->a[slot].head, slot);
            stop_all(POOLS->b[slot].head, slot);
            node = POOLS->used_list;
            while (node != 0) {
                s32 cur = node;
                node = S32AT(node, 0);
                if (S32AT(cur, 4) == slot) {
                    av1_fn_0021f1c8(PS2_ADDR(&POOLS->used_list), cur);
                    av1_fn_0021f390(PS2_ADDR(&POOLS->free_list), cur);
                }
            }
        }
    } else {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (POOLS->owners[i] != 0) func_002A2B00(POOLS->owners[i]);
        }
    }
}
