#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002dcd88(void *object, s32 name, u8 *slot);
extern s32 av1_fn_002dcdb8(void *object, u8 slot);

typedef struct {
    u8 unk0[8];
    s32 parts;
    u32 count;
} Skeleton;

typedef struct {
    u8 unk0[0x1b8];
    s32 skeleton;
    s32 nodes;
    s32 offsets;
} Object;

#define SKELETON(object) ((Skeleton *)PS2_PTR((object)->skeleton))

/* Position of a node in the list; the list's length when it is not there. */
static __inline__ u32 node_index(const Object *object, s32 node) {
    u32 i = 0;
    while (i < SKELETON(object)->count && node != ((const s32 *)PS2_PTR(object->nodes))[i]) i++;
    return i;
}

static __inline__ void offset_add(ps2_u128 *offset, const ps2_u128 *by) {
    ps2_u128 sum;
    PS2_VU0J_V3(add, xyzw, sum, *offset, *by);
    *offset = sum;
}

/* Moves the named part's offset; returns 0 when the object has no such part. */
s32 func_002EFB90(Object *self, s32 name, const ps2_u128 *by) {
    u8 slot;
    u32 i;

    if (!self->skeleton) return 0;
    if (av1_fn_002dcd88(self, name, &slot)) {
        i = node_index(self, av1_fn_002dcdb8(self, slot));
        if (i != SKELETON(self)->count) {
            offset_add((ps2_u128 *)PS2_PTR(self->offsets) + i, by);
            return 1;
        }
    }
    return 0;
}
