#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00157a18(s32 self, s32 flags);
extern void av1_fn_00182118(s32 kind);
extern void av1_fn_0018a0c8(s32 obj);
extern void av1_fn_0029cf08(u32 handle);
extern s32 av1_fn_002aa0b8(u32 handle);
extern u8 av1_g_003ffe18[];
extern u8 av1_g_003ffee0[];
extern u8 av1_g_003fff00[];
extern u8 av1_g_003fffa8[];

#define FIELD(o, off) (*(s32 *)PS2_PTR((o) + (off)))

/* +0x8fc: up to three attached children; +0x908: the object this one is attached to. */
typedef struct {
    u8 pad_000[0x8fc];
    s32 child[3];
    s32 parent;
} Node_182220;

#define NODE(o) ((Node_182220 *)PS2_PTR(o))

/* Releases one owned handle and clears its field. */
#define RELEASE(self, off, release) \
    if (FIELD(self, off) != 0) { \
        release(FIELD(self, off)); \
        FIELD(self, off) = 0; \
    }

/* Destructor: restores the vtables, unlinks the object from its parent and children, frees its handles and runs the base destructor. */
void func_00182220(s32 self, s32 flags) {
    Node_182220 *parent;
    s32 i;

    FIELD(self, 0x1f0) = PS2_ADDR(av1_g_003fff00);
    FIELD(self, 0x218) = PS2_ADDR(av1_g_003ffee0);
    FIELD(self, 0x51c) = PS2_ADDR(av1_g_003ffe18);
    FIELD(self, 0x30) = PS2_ADDR(av1_g_003fffa8);
    av1_fn_00182118(FIELD(self, 0x910));
    RELEASE(self, 0x804, av1_fn_0018a0c8)
    parent = NODE(NODE(self)->parent);
    if (parent != 0) {
        for (i = 0; i < 3; i++) {
            if (parent->child[i] == self) {
                parent->child[i] = 0;
                break;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (NODE(self)->child[i] != 0) {
            NODE(NODE(self)->child[i])->parent = 0;
        }
    }
    RELEASE(self, 0x8e0, av1_fn_002aa0b8)
    RELEASE(self, 0x8e4, av1_fn_002aa0b8)
    RELEASE(self, 0x8f4, av1_fn_002aa0b8)
    RELEASE(self, 0x8e8, av1_fn_0029cf08)
    RELEASE(self, 0x8ec, av1_fn_0029cf08)
    av1_fn_00157a18(self, flags);
}
