#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(s32 a0);
extern void av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380d34(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380e38(s32 a0, s32 a1, s32 a2);
extern u8 *av1_fn_003529f8(u8 *a0, s32 a1, s32 a2);

typedef struct {
    s32 v;
} __attribute__((packed)) T_354fb0;

typedef struct Node_354fb0 {
    s32 next; /* struct Node_354fb0 * */
    u8 pad[0xdc];
} Node_354fb0;

typedef struct {
    s32 free; /* Node_354fb0 * */
    s32 n;
    s32 blocks;
} Pool_354fb0;

typedef struct Obj_354fb0 {
    u8 pad[0xc];
    s32 prev; /* struct Obj_354fb0 * */
    s32 next; /* struct Obj_354fb0 * */
    s32 f14;
} Obj_354fb0;

typedef struct {
    s32 head; /* Obj_354fb0 * */
    s32 tail; /* Obj_354fb0 * */
    u32 pad8;
    s32 count;
} List_354fb0;


static __inline__ s32 vec_new_354fb0(s32 cap, s32 grow) {
    s32 v = av1_fn_0021d158(0x14);
    (*(s32 *)PS2_PTR(v + 0)) = av1_fn_0021d208(cap * 4);
    (*(s32 *)PS2_PTR(v + 8)) = cap;
    (*(s32 *)PS2_PTR(v + 4)) = 0;
    (*(s32 *)PS2_PTR(v + 12)) = grow;
    (*(u8 *)PS2_PTR(v + 16)) = 0;
    *(u8 *)PS2_PTR(v + 17) = 0;
    return v;
}

static __inline__ u8 ins_354fb0(s32 v, s32 idx, T_354fb0 *item) {
    s32 p;
    s32 m;
    if ((*(s32 *)PS2_PTR(v + 4)) == (*(s32 *)PS2_PTR(v + 8))) {
        s32 old = idx * 4;
        s32 sz = (idx + (*(s32 *)PS2_PTR(v + 12))) * 4;
        s32 nd = av1_fn_0021d208(sz);
        if (nd == 0) return 0;
        if ((*(s32 *)PS2_PTR(v + 0)) != 0) {
            av1_fn_00380c84(nd, (*(s32 *)PS2_PTR(v + 0)), old);
            if ((*(s32 *)PS2_PTR(v + 0)) != 0) av1_fn_0021d2b8((*(s32 *)PS2_PTR(v + 0)));
        }
        (*(s32 *)PS2_PTR(v + 0)) = nd;
        (*(s32 *)PS2_PTR(v + 8)) = (*(s32 *)PS2_PTR(v + 8)) + (*(s32 *)PS2_PTR(v + 12));
        if ((*(u8 *)PS2_PTR(v + 16)) != 0) av1_fn_00380e38(nd + old, 0, sz - old);
    }
    p = (*(s32 *)PS2_PTR(v + 0)) + idx * 4;
    m = (*(s32 *)PS2_PTR(v + 4)) - idx;
    if (m != 0) av1_fn_00380d34(p + 4, p, m * 4);
    *(T_354fb0 *)PS2_PTR(p) = *item;
    (*(s32 *)PS2_PTR(v + 4)) = (*(s32 *)PS2_PTR(v + 4)) + 1;
    return 1;
}

static __inline__ u8 push_354fb0(s32 v, T_354fb0 *item) {
    return ins_354fb0(v, (*(s32 *)PS2_PTR(v + 4)), item);
}

static __inline__ u8 add_block_354fb0(Pool_354fb0 *pool, s32 n) {
    Node_354fb0 *blk = (Node_354fb0 *)PS2_PTR(av1_fn_0021d208(n * (s32)sizeof(Node_354fb0)));
    Node_354fb0 *first;
    Node_354fb0 *last;
    Node_354fb0 *nd;
    u32 i;
    if (blk == 0) return 0;
    if (!push_354fb0(pool->blocks, (T_354fb0 *)&blk)) return 0;
#if !defined(__mips__)
    first = last = blk;
#endif
    for (i = 0, nd = blk; i < (u32)n; i++) {
        if (i == 0) first = nd;
        if (i == (u32)n - 1) last = nd;
        nd->next = PS2_ADDR(nd + 1);
        nd++;
    }
    last->next = pool->free;
    pool->free = PS2_ADDR(first);
    return 1;
}

static __inline__ u8 grow_354fb0(Pool_354fb0 *pool) {
    s32 n = pool->n;
    if (n == 0) return 0;
    return add_block_354fb0(pool, n);
}

static __inline__ Node_354fb0 *alloc_354fb0(Pool_354fb0 *pool) {
    Node_354fb0 *node;
    if (pool->blocks == 0) {
        s32 n = pool->n;
        if (n == 0) {
            pool->blocks = vec_new_354fb0(1, 0);
        } else {
            pool->blocks = vec_new_354fb0(8, 4);
        }
        add_block_354fb0(pool, n);
    }
    if (pool->free == 0 && (pool->n == 0 || !add_block_354fb0(pool, pool->n))) return 0;
    node = (Node_354fb0 *)PS2_PTR(pool->free);
    pool->free = node->next;
    return node;
}

u8 *func_00354FB0(u8 *self, s32 a1, s32 a2) {
    u8 *n = (u8 *)alloc_354fb0((Pool_354fb0 *)(self + 0x68));
    if (n != 0) return av1_fn_003529f8(n, a1, a2);
    return 0;
}
