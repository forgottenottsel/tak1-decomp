#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(s32 a0);
extern void av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380d34(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380e38(s32 a0, s32 a1, s32 a2);
extern u8 *av1_gp_0042bb54;

typedef struct {
    s32 v;
} __attribute__((packed)) T_3556f8;

typedef struct Node_3556f8 {
    s32 next; /* struct Node_3556f8 * */
} Node_3556f8;

typedef struct {
    s32 free; /* Node_3556f8 * */
    s32 n;
    s32 blocks;
} Pool_3556f8;

typedef struct Obj_3556f8 {
    u8 pad[0xc];
    s32 prev; /* struct Obj_3556f8 * */
    s32 next; /* struct Obj_3556f8 * */
    s32 f14;
} Obj_3556f8;

typedef struct {
    s32 head; /* Obj_3556f8 * */
    s32 tail; /* Obj_3556f8 * */
    u32 pad8;
    s32 count;
} List_3556f8;


static __inline__ s32 vec_new_3556f8(s32 cap, s32 grow) {
    s32 v = av1_fn_0021d158(0x14);
    (*(s32 *)PS2_PTR(v + 0)) = av1_fn_0021d208(cap * 4);
    (*(s32 *)PS2_PTR(v + 8)) = cap;
    (*(s32 *)PS2_PTR(v + 4)) = 0;
    (*(s32 *)PS2_PTR(v + 12)) = grow;
    (*(u8 *)PS2_PTR(v + 16)) = 0;
    *(u8 *)PS2_PTR(v + 17) = 0;
    return v;
}

static __inline__ u8 ins_3556f8(s32 v, s32 idx, T_3556f8 *item) {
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
    *(T_3556f8 *)PS2_PTR(p) = *item;
    (*(s32 *)PS2_PTR(v + 4)) = (*(s32 *)PS2_PTR(v + 4)) + 1;
    return 1;
}

static __inline__ u8 push_3556f8(s32 v, T_3556f8 *item) {
    return ins_3556f8(v, (*(s32 *)PS2_PTR(v + 4)), item);
}

static __inline__ u8 add_block_3556f8(Pool_3556f8 *pool, s32 n) {
    Node_3556f8 *blk = (Node_3556f8 *)PS2_PTR(av1_fn_0021d208(n * (s32)sizeof(Node_3556f8)));
    Node_3556f8 *first;
    Node_3556f8 *last;
    Node_3556f8 *nd;
    u32 i;
    if (blk == 0) return 0;
    if (!push_3556f8(pool->blocks, (T_3556f8 *)&blk)) return 0;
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

static __inline__ u8 grow_3556f8(Pool_3556f8 *pool) {
    s32 n = pool->n;
    if (n == 0) return 0;
    return add_block_3556f8(pool, n);
}

static __inline__ Node_3556f8 *alloc_3556f8(Pool_3556f8 *pool) {
    Node_3556f8 *node;
    if (pool->blocks == 0) {
        s32 n = pool->n;
        if (n == 0) {
            pool->blocks = vec_new_3556f8(1, 0);
        } else {
            pool->blocks = vec_new_3556f8(8, 4);
        }
        add_block_3556f8(pool, n);
    }
    if (pool->free == 0 && (pool->n == 0 || !add_block_3556f8(pool, pool->n))) return 0;
    node = (Node_3556f8 *)PS2_PTR(pool->free);
    pool->free = node->next;
    return node;
}

u8 *func_003556F8(void) {
    return (u8 *)alloc_3556f8((Pool_3556f8 *)av1_gp_0042bb54);
}
