#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0040f0a0[]; /* vtable of Node */
extern s32 av1_fn_0021d158(s32 size); /* allocates memory */
extern void av1_fn_002364e8(s32 node, s32 source, s32 a2, s32 a3, s32 pool);

typedef struct {
    s32 pool;     /* 0x00: address of the pool it came from, 0 if allocated on its own */
    u32 prev;     /* 0x04: offsets of the neighbouring blocks and of this block's end */
    u32 next;     /* 0x08 */
    u32 end;      /* 0x0c */
    s32 vtable;   /* 0x10 */
    u8 pad14[0xc];
    s32 links[6]; /* 0x20 */
    u8 pad38[4];
    u8 flag;      /* 0x3c */
} Node;

typedef struct {
    s32 buffer; /* 0x00 */
    u8 pad04[8];
    u32 top;    /* 0x0c */
    u32 last;   /* 0x10 */
    u32 size;   /* 0x14 */
} Pool;

typedef struct {
    u8 pad00[0x28];
    s32 owner; /* 0x28 */
    s32 value; /* 0x2c */
} Target;

#define NODE_SIZE 0x40

/* Virtual call on an object whose vtable is at +0x30. */
#define VT(o) (*(s32 *)PS2_PTR((o) + 0x30))
#define VCALL1(o, slot, a) \
    PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(VT(o) + (slot) + 4))((o) + *(s16 *)PS2_PTR(VT(o) + (slot)), (a))

/* Takes a block off the top of the pool; 0 when it is full. */
static __inline__ s32 pool_take(s32 address) {
    Pool *pool = (Pool *)PS2_PTR(address);
    s32 r;
    if (!(pool->top + NODE_SIZE < pool->size)) {
        r = 0;
    } else {
        s32 at = pool->buffer + (s32)pool->top;
        Node *node = (Node *)PS2_PTR(at);
        node->prev = pool->last;
        pool->last = pool->top;
        pool->top = pool->top + NODE_SIZE;
        node->next = pool->top;
        node->end = pool->top;
        r = at;
    }
    return r;
}

static __inline__ void node_init(s32 address, s32 pool) {
    Node *node = (Node *)PS2_PTR(address);
    node->pool = pool;
    node->links[0] = 0;
    node->vtable = PS2_ADDR(av1_g_0040f0a0);
    node->links[1] = 0;
    node->links[2] = 0;
    node->links[3] = 0;
    node->links[4] = 0;
    node->links[5] = 0;
    node->flag = 0;
}

static __inline__ s32 node_new(s32 pool) {
    if (pool != 0) {
        s32 node = pool_take(pool);
        if (node != 0) node_init(node, pool);
        return node;
    } else {
        s32 node = av1_fn_0021d158(NODE_SIZE);
        node_init(node, 0);
        return node;
    }
}

/* Attaches a new node, built from what `self` makes of `target`, and stores it in *out. */
s32 func_00236340(s32 self, const Target *target, s32 a2, s32 *out, s32 pool) {
    s32 source;

    if (self == target->owner) return 0;
    source = VCALL1(self, 0x10, PS2_ADDR(target));
    if (source == 0) return 0;
    *out = node_new(pool);
    if (*out == 0) {
        VCALL1(self, 0x18, 0);
        return 0;
    }
    av1_fn_002364e8(*out, source, target->value, a2, pool);
    return VCALL1(self, 0x18, *out);
}
