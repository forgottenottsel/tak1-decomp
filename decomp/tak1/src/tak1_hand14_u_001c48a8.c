#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00151640(void *clips, s32 clip);
extern void av1_fn_0018fa60(s32 thing, s32 owner);
extern void av1_fn_001be388(s32 owner, s32 on);
extern void av1_fn_001be4d0(s32 owner, s32 on);
extern void av1_fn_001c0c48(s32 owner, s32 clip);
extern void av1_fn_001c7128(void *held, s32 on);
extern ps2_u128 av1_fn_001c7180(void *held);
extern void av1_fn_002dc8b8(s32 thing, f32 delay);

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 delta; s16 pad02; s32 function; } Method;
/* Animation channel of the item in hand. */
typedef struct { u8 pad000[0x40]; u8 clips[0x1fc]; s32 mode; } HeldItem;
typedef struct {
    u8 pad0000[0x40];
    ps2_u128 position;  /* 0x0040 */
    Vec3 axes[3];       /* 0x0050 */
    u8 pad0074[0x30];
    s32 anim;           /* 0x00a4 */
    u8 pad00a8[0x3da8];
    HeldItem held;      /* 0x3e50 */
    u8 pad4090[0x404];
    s32 carried;        /* 0x4494 */
} Owner;
typedef struct { u8 pad00[0x90]; Method release; u8 pad98[0x10]; Method moved; } ThingVtbl;
typedef struct { u8 pad00[0x30]; s32 vtable; u8 pad34[0xc]; ps2_u128 position; } Thing;
typedef struct { s32 unk00; s32 last_item; u8 pad08[0x310]; s32 item; u8 pad31c[0x64]; s32 owner; } Bag;

#define OWNER(bag) ((Owner *)PS2_PTR((bag)->owner))
#define THING_PTR(address) ((Thing *)PS2_PTR(address))
#define VTABLE(thing) ((const ThingVtbl *)PS2_PTR((thing)->vtable))

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
/* v times the 3x3 matrix whose rows are m[0..2]. */
static __inline__ ps2_u128 rotate(const Vec3 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0].x + y * m[1].x + z * m[2].x, x * m[0].y + y * m[1].y + z * m[2].y,
                    x * m[0].z + y * m[1].z + z * m[2].z);
}
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}
static __inline__ void thing_release(Thing *thing) {
    PS2_CALLFN(void, (void *), VTABLE(thing)->release.function)((u8 *)thing + VTABLE(thing)->release.delta);
}
static __inline__ void thing_moved(Thing *thing) {
    PS2_CALLFN(void, (void *), VTABLE(thing)->moved.function)((u8 *)thing + VTABLE(thing)->moved.delta);
}
static __inline__ void held_play(HeldItem *held, s32 clip, s32 mode) {
    av1_fn_00151640(held->clips, clip);
    held->mode = mode;
}

/* Puts the item in hand away: a carried thing is dropped (or removed), and the hand goes back to rest. */
void func_001C48A8(Bag *self, s32 remove) {
    switch (self->item) {
        case 2:
            av1_fn_001be4d0(self->owner, 0);
            break;
        case 1:
            av1_fn_001be388(self->owner, 0);
            break;
        case 4: case 7: case 8: case 11: case 12: case 15: case 17: case 21: case 22: case 23:
        case 25: case 27: case 28: case 29: case 30: {
            Thing *carried = THING_PTR(OWNER(self)->carried);
            if (carried != 0) {
                if (remove) {
                    av1_fn_002dc8b8(PS2_ADDR(carried), 0.0f);
                } else {
                    ps2_u128 offset = vec_make(-0.2f, 0.0f, 0.1f);
                    carried->position = add(av1_fn_001c7180(&OWNER(self)->held), rotate(OWNER(self)->axes, offset));
                    thing_release(THING_PTR(OWNER(self)->carried));
                    thing_moved(THING_PTR(OWNER(self)->carried));
                    av1_fn_0018fa60(OWNER(self)->carried, self->owner);
                }
                OWNER(self)->carried = 0;
            }
        }
        /* fall through */
        case 3: case 5: case 9: case 10: case 14: case 18: case 38: case 41:
            av1_fn_001c7128(&OWNER(self)->held, 0);
            held_play(&OWNER(self)->held, 0x3f, 1);
            break;
        case 0: case 6: case 13: case 16: case 19: case 20: case 24: case 26: case 31: case 32:
        case 33: case 34: case 35: case 36: case 37: case 39: case 40:
            break;
    }
    self->item = 0;
    self->last_item = 0;
    av1_fn_001c0c48(self->owner, 0x3e8001e);
    av1_fn_001be4d0(self->owner, 0);
    av1_fn_001be388(self->owner, 0);
}
