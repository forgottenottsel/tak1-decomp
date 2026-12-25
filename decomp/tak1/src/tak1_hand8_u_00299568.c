#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00253cc0(void);
extern s32 av1_fn_0025ac28(u16 id, u16 mask);
extern s32 av1_fn_0028b628(s32 self, u16 group, s32 id, u16 a, u16 b, const char *name, s32 c);
extern s32 av1_fn_0028e020(s32 table, u32 index);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))

/* Offset within the file -> address. */
#define RELOCATE(base, off) (S32AT(base, off) = (base) + S32AT(base, off))
/* A resource index with a bit of this mask set refers to the second table. */
#define SECOND_TABLE 0xff000000

/* Turns the resource index at +4 into the resource's address. */
static __inline__ void resolve(s32 obj, s32 table1, s32 table2, u32 mask) {
    u32 index = S32AT(obj, 4);
    if (index & mask) S32AT(obj, 4) = av1_fn_0028e020(table2, index);
    else S32AT(obj, 4) = av1_fn_0028e020(table1, index);
}

/* Fixes up a loaded level file: offsets become addresses, resource indices become pointers, and the
 * textures' ids get registered. */
void func_00299568(s32 file, s32 table1, s32 table2) {
    s32 i;
    s32 j;
    s32 obj;
    s32 node;

    if (S32AT(file, 0x58) != 0) RELOCATE(file, 0x5c);
    else S32AT(file, 0x5c) = 0;

    if (S32AT(file, 0x74) != 0) {
        obj = RELOCATE(file, 0x78);
        while (obj != 0) {
            av1_fn_00380e38(PS2_PTR(obj + 0x1c), 0, 2);
            if (S32AT(obj, 0) != 0) RELOCATE(obj, 0);
            obj = S32AT(obj, 0);
        }
    } else {
        S32AT(file, 0x78) = 0;
    }
    RELOCATE(file, 0x54);
    RELOCATE(file, 0x88);
    RELOCATE(file, 0x80);
    RELOCATE(file, 0x90);
    S32AT(file, 0x64) = av1_fn_00253cc0();

    obj = S32AT(file, 0x5c);
    for (i = 0; i < S32AT(file, 0x58); i++) {
        resolve(obj, table1, table2, SECOND_TABLE);
        obj += 0x70;
    }

    node = S32AT(file, 0x78);
    i = 0;
    if (i < S32AT(file, 0x74)) {
        u32 mask = SECOND_TABLE;
        do {
            u16 *id;
            resolve(node, table1, table2, mask);
            id = (u16 *)PS2_PTR(S32AT(node, 4) + 6);
            for (j = 0; j < *(u8 *)PS2_PTR(S32AT(node, 4) + 4); j++) {
                if (av1_fn_0025ac28(*id, 4)) av1_fn_0028b628(file, 9, *(s16 *)id, 0, 0, 0, 0);
                if (av1_fn_0025ac28(*id, 16)) av1_fn_0028b628(file, 9, *(s16 *)id, 1, 0, 0, 0);
                id += 20;
            }
            node = S32AT(node, 0);
            i++;
        } while (i < S32AT(file, 0x74));
    }
}
