#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_003653e0(s32 list, s32 flags); /* list destructor */
extern void av1_fn_00352378(s32 self, s32 entry);
extern void av1_fn_0021d348(s32 mem);             /* free */
extern void av1_fn_00351f50(s32 self, s32 page, f32 t);
extern void av1_fn_00362338(s32 item);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define VDELTA(vt, slot) (*(s16 *)PS2_PTR((vt) + (slot)))
#define VFN(vt, slot) S32AT(vt, (slot) + 4)

typedef struct {
    s32 head;
    s32 tail;
    u8 owns_nodes;
    s32 count;
} NodeList;

#define NODE_PREV(n) S32AT(n, 0x70)
#define NODE_NEXT(n) S32AT(n, 0x74)

/* Unlinks a node, deleting it if the list owns its nodes. */
static __inline__ void list_remove(NodeList *list, s32 n) {
    if (list->head == n) {
        list->head = NODE_NEXT(n);
    } else {
        NODE_NEXT(NODE_PREV(n)) = NODE_NEXT(n);
    }
    if (list->tail == n) {
        list->tail = NODE_PREV(n);
    } else {
        NODE_PREV(NODE_NEXT(n)) = NODE_PREV(n);
    }
    if (list->owns_nodes) {
        if (n != 0) {
            PS2_CALLFN(void, (s32, s32), VFN(S32AT(n, 0x28), 8))(n + VDELTA(S32AT(n, 0x28), 8), 3);
        }
    } else {
        NODE_PREV(n) = 0;
        NODE_NEXT(n) = 0;
    }
    list->count--;
}

/* Clears the menu: frees its lists, its four entries, all nodes and its buffer, then resets page and cursor. */
void func_00351520(s32 self) {
    s32 i;
    s32 n;

    if (S32AT(self, 0x1a0) != 0) {
        av1_fn_003653e0(S32AT(self, 0x1a0), 3);
    }
    S32AT(self, 0x1a0) = 0;
    S32AT(self, 0x1a4) = 0;
    for (i = 0; i < 4; i++) {
        av1_fn_00352378(self, self + 0x1a8 + i * 0x1c);
    }
    while ((n = S32AT(self, 0x218)) != 0) {
        list_remove((NodeList *)PS2_PTR(self + 0x218), n);
    }
    if (S32AT(self, 0xd4) != 0) {
        av1_fn_003653e0(S32AT(self, 0xd4), 3);
    }
    S32AT(self, 0xd4) = 0;
    if (S32AT(self, 0xdc) != 0) {
        av1_fn_0021d348(S32AT(self, 0xdc));
    }
    S32AT(self, 0xdc) = 0;
    S32AT(self, 0xe0) = 0;
    av1_fn_00351f50(self, S32AT(self, 0xe4), F32AT(self, 0xe8));
    av1_fn_00362338(self + 0xf4);
}
