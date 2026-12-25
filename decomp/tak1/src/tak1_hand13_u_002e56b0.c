#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002dee40(void *list, void *box);  /* adds a box to a list, gives its node */
extern s32 av1_g_0042c698;
extern u8 av1_g_002e6f60[];

typedef struct {
    f32 low[2];      /* 0x00 */
    f32 high[2];     /* 0x08 */
} Bounds;

typedef struct {
    u8 pad_00[0x10];
    s32 flags;       /* 0x010 */
    u8 pad_14[0x1b8];
    Bounds bounds;   /* 0x1cc */
    s32 node;        /* 0x1dc: Node */
} Box;

typedef struct {
    s32 box;         /* 0x00: Box */
    u8 pad_04[0x10];
    s32 next;        /* 0x14: Node */
    u8 pad_18[0x14];
    s32 before[2];   /* 0x2c: Node, sorted along each axis */
    s32 after[2];    /* 0x34: Node */
    u8 pad_3c[0x10];
    s32 on_remove;   /* 0x4c */
    s32 owner;       /* 0x50: Space */
} Node;

typedef struct {
    s32 first;       /* 0x00: Node */
    u8 pad_04[8];
} List;

typedef struct {
    List nodes;      /* 0x00 */
    u8 pad_0c[4];
    s32 next;        /* 0x10: Group */
} Group;

/* The boxes sorted along each axis. */
typedef struct {
    s32 first[2];    /* 0x00: Node */
    s32 last[2];     /* 0x08: Node */
} Sorted;

typedef struct {
    u8 pad_00[0x14];
    Sorted sorted;   /* 0x14 */
    List moving;     /* 0x24 */
    List fixed;      /* 0x30 */
    s32 groups;      /* 0x3c: Group */
} Space;

static __inline__ u8 holds(const List *list, const Box *box) {
    const Node *node;
    for (node = (const Node *)PS2_PTR(list->first); node != 0; node = (const Node *)PS2_PTR(node->next)) {
        if (PS2_ADDR(box) == node->box) {
            return 1;
        }
    }
    return 0;
}

/* 1 when the middle of a lies above the middle of b, -1 when below, 0 when they are level. */
static __inline__ s32 compare_middle(const Bounds *a, const Bounds *b, u32 axis) {
    f32 distance;
    if (axis == 0) {
        distance = (a->low[0] + a->high[0]) * 0.5f - (b->low[0] + b->high[0]) * 0.5f;
    } else {
        distance = (a->low[1] + a->high[1]) * 0.5f - (b->low[1] + b->high[1]) * 0.5f;
    }
    if (distance > 0.0001f) {
        return 1;
    }
    if (distance < -0.0001f) {
        return -1;
    }
    return 0;
}

static __inline__ void append(Sorted *sorted, Node *node, u32 axis) {
    if (sorted->first[axis] == 0) {
        sorted->last[axis] = PS2_ADDR(node);
        sorted->first[axis] = PS2_ADDR(node);
        node->after[axis] = 0;
        node->before[axis] = 0;
    } else {
        node->after[axis] = 0;
        node->before[axis] = sorted->last[axis];
        ((Node *)PS2_PTR(sorted->last[axis]))->after[axis] = PS2_ADDR(node);
        sorted->last[axis] = PS2_ADDR(node);
    }
}

static __inline__ void insert_before(Sorted *sorted, Node *node, Node *other, u32 axis) {
    if (other->before[axis] != 0) {
        ((Node *)PS2_PTR(other->before[axis]))->after[axis] = PS2_ADDR(node);
    } else {
        sorted->first[axis] = PS2_ADDR(node);
    }
    node->before[axis] = other->before[axis];
    node->after[axis] = PS2_ADDR(other);
    other->before[axis] = PS2_ADDR(node);
}

static __inline__ void insert_sorted(Sorted *sorted, Node *node) {
    u32 axis;
    for (axis = 0; axis < 2; axis++) {
        if (sorted->first[axis] == 0) {
            append(sorted, node, axis);
        } else {
            const Box *own = (const Box *)PS2_PTR(node->box);
            Node *other = (Node *)PS2_PTR(sorted->first[axis]);
            while (other != 0) {
                if (compare_middle(&((const Box *)PS2_PTR(other->box))->bounds, &own->bounds, axis) <= 0) {
                    break;
                }
                other = (Node *)PS2_PTR(other->after[axis]);
            }
            if (other == 0) {
                append(sorted, node, axis);
            } else {
                insert_before(sorted, node, other, axis);
            }
        }
    }
}

/* Adds a box to the space, and to its two lists sorted along the axes, unless it is there already. */
void func_002E56B0(Space *space, Box *box) {
    const Group *group;
    Node *node;
    for (group = (const Group *)PS2_PTR(space->groups); group != 0; group = (const Group *)PS2_PTR(group->next)) {
        if (holds(&group->nodes, box)) {
            return;
        }
    }
    if (holds(&space->moving, box)) {
        return;
    }
    if (holds(&space->fixed, box)) {
        return;
    }
    if (box->flags & av1_g_0042c698) {
        node = (Node *)PS2_PTR(av1_fn_002dee40(&space->fixed, box));
    } else {
        node = (Node *)PS2_PTR(av1_fn_002dee40(&space->moving, box));
    }
    node->owner = PS2_ADDR(space);
    node->on_remove = PS2_ADDR(av1_g_002e6f60);
    insert_sorted(&space->sorted, node);
    box->node = PS2_ADDR(node);
}
