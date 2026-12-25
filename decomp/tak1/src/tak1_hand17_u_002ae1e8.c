#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028e020(s32 list, s32 index);
extern s32 av1_fn_002ae118(s32 handle);
extern u8 av1_g_00440f30[];
extern f32 av1_g_00429cf4[];
extern s32 func_002AE1E8(s32 owner, s32 parts, s32 handle);

typedef struct { u16 count; } __attribute__((packed)) PartList; /* not aligned */

typedef struct {
    s32 next;
    s32 handle;             /* 0x004 */
    u8 pad_008[0x8c8];
    s32 owner;              /* 0x8d0 */
    s32 parts;              /* 0x8d4 */
    s32 part_count;         /* 0x8d8 */
    u8 pad_8dc[0x37];
    u8 locked;              /* 0x913 */
} Recorder;

typedef struct {
    u8 pad_00[0xc];
    f32 weight;             /* 0x0c */
} Part;

typedef struct {
    u8 pad_00[0x10];
    s32 active;             /* 0x10 */
} Pool;

#define POOL ((Pool *)(void *)av1_g_00440f30)
#define PART_COUNT(parts) (((PartList *)PS2_PTR(parts))->count)

/* Gives a recorder the object and the parts it follows; without a handle, every active recorder. A last part
 * that only marks the end is not counted. */
s32 func_002AE1E8(s32 owner, s32 parts, s32 handle) {
    if (handle != 0) {
        Recorder *r = (Recorder *)PS2_PTR(av1_fn_002ae118(handle));
        if (r == 0) return 0;
        if (r->locked != 0) return 1;
        r->owner = owner;
        r->parts = parts;
        if (parts != 0) {
            r->part_count = PART_COUNT(parts);
            if (((Part *)PS2_PTR(av1_fn_0028e020(parts, PART_COUNT(parts) - 1)))->weight == av1_g_00429cf4[0]) {
                r->part_count = PART_COUNT(parts) - 1;
            }
        }
        return 1;
    } else {
        s32 node;
        s32 all = 1;
        for (node = POOL->active; node != 0; node = ((Recorder *)PS2_PTR(node))->next) {
            if (func_002AE1E8(owner, parts, ((Recorder *)PS2_PTR(node))->handle) == 0) all = 0;
        }
        return all;
    }
}
