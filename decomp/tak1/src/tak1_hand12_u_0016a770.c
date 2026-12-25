#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x78]; s32 effect; } Prefab;
typedef struct { u8 pad00[0x2c]; s32 prefab; } Item;
typedef struct { s32 item; u8 pad04[4]; s32 object; } Slot;

extern const s32 av1_g_003e27e8[];
extern u8 av1_g_0042cdf0[8];
extern f32 av1_g_0042b844;
extern f32 av1_g_0042b84c;
extern s32 av1_fn_002c5ee0(void *random, s32 low, s32 high);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern s32 av1_fn_002be098(void *self, s32 arg);
extern s32 av1_fn_002dcde0(s32 object, s32 name);
extern void av1_fn_0029c1d8(s32 effect, s32 object, s32 bone, ps2_u128 angles, f32 scale, f32 delay);

#define RANDOM(low, high) av1_fn_002c5f90(av1_g_0042cdf0, low, high)

static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }

/* Script op: starts an item's effect on a random bone, at a random angle. */
void func_0016A770(void *self, s32 arg) {
    s32 name = av1_g_003e27e8[av1_fn_002c5ee0(av1_g_0042cdf0, 0, 14)];
    const Slot *slot = PS2_PTR(av1_fn_002be098(self, arg));
    s32 effect = ((const Prefab *)PS2_PTR(((const Item *)PS2_PTR(slot->item))->prefab))->effect;
    s32 object = slot->object;
    s32 bone = av1_fn_002dcde0(object, name);
    ps2_u128 angles;
#if !defined(__mips__)
    angles = PS2_U128_ZERO; /* retail leaves w unset */
#endif
    angles = with_x(angles, RANDOM(0.0f, av1_g_0042b84c));
    angles = with_y(angles, RANDOM(0.0f, av1_g_0042b844));
    angles = with_z(angles, RANDOM(0.0f, av1_g_0042b84c));
    av1_fn_0029c1d8(effect, object, bone, angles, RANDOM(0.0f, 1.0f), 0.0f);
}
