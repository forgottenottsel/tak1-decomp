#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002b8c28(s32 id);

typedef struct { u8 pad000[0x160]; s32 id; } Node;
/* On disk first_node and second_node hold ids, in memory they hold addresses. */
typedef struct { s32 first_node; s32 pad04; s32 second_node; s32 pad0c; ps2_u128 data[8]; } Link;

/* Saves the link to `file` with ids in place of node addresses, or loads it back. */
void func_00321680(Link *link, Link *file, s32 saving) {
    if (saving) {
        *file = *link;
        file->first_node = ((const Node *)PS2_PTR(link->first_node))->id;
        if (link->second_node != 0) file->second_node = ((const Node *)PS2_PTR(link->second_node))->id;
    } else {
        *link = *file;
        link->first_node = av1_fn_002b8c28(link->first_node);
        link->second_node = av1_fn_002b8c28(link->second_node);
    }
}
