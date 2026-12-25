/* 0x1ba828: takes every transform item out of the bag of the actor. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {

extern const char av1_g_004240d8[]; /* "transform" */
extern void av1_fn_001c4750(void * bag, s32 item, s32 flags, s32 count);
extern void av1_fn_00288230(const char *name, ps2_u128 position, s32 a2);
extern void av1_fn_002a2f48(const char *name, void *position, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8,
                            f32 f0, f32 f1, f32 f2, f32 f3);

static __inline__ bool is_same(s32 a, s32 b) { return a == b; }

struct Slot { u32 count; u32 flags; s32 unused; };
struct Bag {
    u8 pad000[0x18];
    Slot slots[64];   /* 0x18 */
    s32 active_item;  /* 0x318 */
    s32 pad31c;
    s32 power_item;   /* 0x320 */
    /* The item is in use, is the power in use, or is carried. */
    bool has(s32 item) const { return is_same(active_item, item) || is_same(power_item, item) || slots[item].count != 0; }
    void remove(s32 item) { av1_fn_001c4750(this, item, 0, 1); }
};
struct Actor {
    u8 pad0000[0x40];
    ps2_u128 position; /* 0x40 */
    u8 pad0050[0x3df8];
    s32 bag;           /* 0x3e48 */
};
#define BAG(self) ((Bag *)PS2_PTR((self)->bag))

/* With an effect and a sound if asked for and there was such an item. */
void func_001BA828(Actor *self, s32 show) {
    s32 taken = 0;

    if (BAG(self)->has(0x20)) {
        BAG(self)->remove(0x20);
        taken = 1;
    }
    if (BAG(self)->has(0x21)) {
        BAG(self)->remove(0x21);
        taken = 1;
    }
    if (BAG(self)->has(0x22)) {
        BAG(self)->remove(0x22);
        taken = 1;
    }
    if (BAG(self)->has(0x23)) {
        BAG(self)->remove(0x23);
        taken = 1;
    }
    if (BAG(self)->has(0x25)) {
        BAG(self)->remove(0x25);
        taken = 1;
    }
    if (BAG(self)->has(0x14)) {
        BAG(self)->remove(0x14);
        taken = 1;
    }
    if (BAG(self)->has(0x1a)) {
        BAG(self)->remove(0x1a);
        taken = 1;
    }
    if (BAG(self)->has(0x1f)) {
        BAG(self)->remove(0x1f);
        taken = 1;
    }
    if (show && taken) {
        av1_fn_002a2f48(av1_g_004240d8, &self->position, 0, 0, 0, 0, 0, -1, 0, 0.0f, 1.0f, 1.0f, 1.0f);
        av1_fn_00288230(av1_g_004240d8, self->position, 0);
    }
}

}
