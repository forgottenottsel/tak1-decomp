#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad0000[0xc4];
    s32 next;        /* 0x0c4 */
    u8 pad00c8[0xc];
    s32 bone;        /* 0x0d4 */
    s32 attachment;  /* 0x0d8 */
} Node;

typedef struct { s32 model; s32 nodes; } Slot;
typedef struct { u8 pad[8]; s32 variant; s32 pad000c; s32 slots; } Rig;

extern s32 av1_fn_002c1a10(s32 names, s32 variant);
extern s32 av1_fn_002bee88(s32 model, s32 name);
extern void av1_fn_002bf1d8(void *node, const void *turn);

#define SLOTS(rig) ((Slot *)PS2_PTR((rig)->slots))

static __inline__ s32 slot_tag(s32 model, s32 by_variant) { return by_variant ? (model | 1) : model; }

/* Puts a model (0 for none) in one of the rig's slots and attaches the slot's nodes to the model's bones of the same name.
 * Flag 0x10 marks the slot as using the names of the rig's variant; the mark is the model's low bit. */
void func_002C1AD0(s32 model, Rig *rig, u8 index, s32 flags) {
    Node *node;

    if (SLOTS(rig)[index].model == slot_tag(model, flags & 0x10)) return;
    for (node = (Node *)PS2_PTR(SLOTS(rig)[index].nodes); node; node = (Node *)PS2_PTR(node->next)) {
        s32 name;
        if (flags & 0x10) name = av1_fn_002c1a10(node->attachment + 0xb0, rig->variant);
        else name = node->attachment + 0xb0;
        node->bone = av1_fn_002bee88(model, name);
        if (node->bone) av1_fn_002bf1d8(node, PS2_PTR(node->bone + 0x14));
    }
    SLOTS(rig)[index].model = slot_tag(model, flags & 0x10);
}
