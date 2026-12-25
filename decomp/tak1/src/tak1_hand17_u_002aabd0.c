#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002a73b0(s32 effect);
extern u8 av1_g_00440d10[];
extern f32 av1_g_00429cb4[];

typedef struct {
    u8 pad_00[4];
    u32 flags;              /* 0x04 */
    s32 slot;               /* 0x08 */
    u8 pad_0c[0x14];
    ps2_u128 range;         /* 0x20 */
    u8 pad_30[0x40];
    s32 parent;             /* 0x70 */
    u8 pad_74[0x40];
    f32 size;               /* 0xb4 */
    u8 pad_b8[8];
    s32 next;               /* 0xc0 */
} Effect;

typedef struct {
    u8 pad_00[0x20];
    struct { s32 head; s32 pad[3]; } live[3]; /* 0x20: live effects per owner slot */
} EffectPools;

#define POOLS ((EffectPools *)(void *)av1_g_00440d10)
#define EFFECT(p) ((Effect *)PS2_PTR(p))

/* Gives an effect a new size: stops the effects that belong to it and has its range worked out again. */
void func_002AABD0(Effect *self, f32 size) {
    if (size != self->size) {
        s32 effect = POOLS->live[self->slot].head;
        while (effect != 0) {
            s32 current = effect;
            effect = EFFECT(current)->next;
            if (EFFECT(current)->parent == PS2_ADDR(self)) av1_fn_002a73b0(current);
        }
        PS2_VU0J_SETI_K(x, self->range, av1_g_00429cb4[0]);
        self->flags |= 0x800;
        self->size = size;
    }
}
