#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define MAX_CHILDREN 8

/* Tree node as stored in a file: item offsets, then one offset per child whose bit is set in child_mask. */
typedef struct {
    u16 child_mask;
    u16 item_count;
    s32 offsets[1];
} TreeNode;

static __inline__ s32 *child_offsets(TreeNode *node) {
    return &node->offsets[node->item_count];
}

static __inline__ s32 count_children(const TreeNode *node) {
    u32 mask = node->child_mask;
    s32 count = 0;
    s32 i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        count += mask & 1;
        mask >>= 1;
    }
    return count;
}

/* One entry per possible child, 0 where there is none. */
static __inline__ void get_children(TreeNode *node, s32 *children) {
    u32 mask = node->child_mask;
    const s32 *next = child_offsets(node);
    s32 i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        u32 has_child = mask & 1;
        mask >>= 1;
        if (!has_child) {
            children[i] = 0;
        } else {
            children[i] = *next++;
        }
    }
}

static __inline__ void relocate(s32 *offsets, s32 count, s32 base) {
    s32 i;
    for (i = 0; i < count; i++) {
        offsets[i] = base + offsets[i];
    }
}

/* Turn the file offsets of a tree node and everything below it into addresses. */
void func_0024B350(TreeNode *node, s32 base) {
    s32 children[MAX_CHILDREN];
    s32 *offsets = node->offsets;
    s32 *child;
    s32 i;
    s32 count;
    s32 n;
    for (i = 0; i < node->item_count; i++) {
        *offsets = base + *offsets;
        offsets++;
    }
    count = count_children(node);
    relocate(child_offsets(node), count, base);
    get_children(node, children);
    child = children;
    for (n = 0; n < MAX_CHILDREN; n++) {
        s32 address = *child++;
        if (address != 0) func_0024B350((TreeNode *)PS2_PTR(address), base);
    }
}
