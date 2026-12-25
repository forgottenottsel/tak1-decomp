#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 next; s32 object; u16 kind; } Node;
typedef struct { u8 pad00[0x34]; s32 node; u16 kind; } Search;

extern u8 av1_g_00441178[];
#define SEARCH ((Search *)av1_g_00441178)

#define NODE(address) ((const Node *)PS2_PTR(address))

s32 func_0028BA08(s32 list) {
    s32 object;
    SEARCH->node = list;
    while (SEARCH->node) {
        if (NODE(SEARCH->node)->kind == SEARCH->kind) break;
        SEARCH->node = NODE(SEARCH->node)->next;
    }
    if (!SEARCH->node) return 0;
    object = NODE(SEARCH->node)->object;
    SEARCH->node = NODE(SEARCH->node)->next;
    return object;
}
