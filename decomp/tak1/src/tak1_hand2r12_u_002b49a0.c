#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(s32 a0);
extern void av1_fn_00380c84(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380d34(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380e38(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_002a27e0(u8 *a0, s32 *a1, s32 *a2);
extern u8 *av1_g_00441578;
extern u8 *av1_fn_002b5250(u8 *p0);
extern s32 av1_fn_002a43f8(s32 a0, s32 a1);
extern void av1_fn_002b53f0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0);

typedef struct {
    s32 v;
} __attribute__((packed)) T_2b49a0;

typedef struct Node_2b49a0 {
    s32 next; /* struct Node_2b49a0 * */
    u8 pad[0xac];
} Node_2b49a0;

typedef struct {
    s32 free; /* Node_2b49a0 * */
    s32 n;
    s32 blocks;
} Pool_2b49a0;

typedef struct Obj_2b49a0 {
    u8 pad[0xc];
    s32 prev; /* struct Obj_2b49a0 * */
    s32 next; /* struct Obj_2b49a0 * */
    s32 f14;
} Obj_2b49a0;

typedef struct {
    s32 head; /* Obj_2b49a0 * */
    s32 tail; /* Obj_2b49a0 * */
    u32 pad8;
    s32 count;
} List_2b49a0;


static __inline__ s32 vec_new_2b49a0(s32 cap, s32 grow) {
    s32 v = av1_fn_0021d158(0x14);
    (*(s32 *)PS2_PTR(v + 0)) = av1_fn_0021d208(cap * 4);
    (*(s32 *)PS2_PTR(v + 8)) = cap;
    (*(s32 *)PS2_PTR(v + 4)) = 0;
    (*(s32 *)PS2_PTR(v + 12)) = grow;
    (*(u8 *)PS2_PTR(v + 16)) = 0;
    *(u8 *)PS2_PTR(v + 17) = 0;
    return v;
}

static __inline__ u8 ins_2b49a0(s32 v, s32 idx, T_2b49a0 *item) {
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
    *(T_2b49a0 *)PS2_PTR(p) = *item;
    (*(s32 *)PS2_PTR(v + 4)) = (*(s32 *)PS2_PTR(v + 4)) + 1;
    return 1;
}

static __inline__ u8 push_2b49a0(s32 v, T_2b49a0 *item) {
    return ins_2b49a0(v, (*(s32 *)PS2_PTR(v + 4)), item);
}

static __inline__ u8 add_block_2b49a0(Pool_2b49a0 *pool, s32 n) {
    Node_2b49a0 *blk = (Node_2b49a0 *)PS2_PTR(av1_fn_0021d208(n * (s32)sizeof(Node_2b49a0)));
    Node_2b49a0 *first;
    Node_2b49a0 *last;
    Node_2b49a0 *nd;
    u32 i;
    if (blk == 0) return 0;
    if (!push_2b49a0(pool->blocks, (T_2b49a0 *)&blk)) return 0;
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

static __inline__ u8 grow_2b49a0(Pool_2b49a0 *pool) {
    s32 n = pool->n;
    if (n == 0) return 0;
    return add_block_2b49a0(pool, n);
}

static __inline__ Node_2b49a0 *alloc_2b49a0(Pool_2b49a0 *pool) {
    Node_2b49a0 *node;
    if (pool->blocks == 0) {
        s32 n = pool->n;
        if (n == 0) {
            pool->blocks = vec_new_2b49a0(1, 0);
        } else {
            pool->blocks = vec_new_2b49a0(8, 4);
        }
        add_block_2b49a0(pool, n);
    }
    if (pool->free == 0 && (pool->n == 0 || !add_block_2b49a0(pool, pool->n))) return 0;
    node = (Node_2b49a0 *)PS2_PTR(pool->free);
    pool->free = node->next;
    return node;
}

typedef struct LNode_2b49a0 {
    s32 prev; /* struct LNode_2b49a0 * */
    s32 next; /* struct LNode_2b49a0 * */
} LNode_2b49a0;

typedef struct {
    s32 head; /* LNode_2b49a0 * */
    s32 tail; /* LNode_2b49a0 * */
    u32 pad8;
    s32 count;
} LList_2b49a0;

static __inline__ void append_2b49a0(LList_2b49a0 *l, LNode_2b49a0 *o) {
    if (l->head == 0) {
        l->tail = PS2_ADDR(o);
        l->head = PS2_ADDR(o);
        o->next = 0;
        o->prev = 0;
    } else {
        o->next = 0;
        o->prev = l->tail;
        ((LNode_2b49a0 *)PS2_PTR(l->tail))->next = PS2_ADDR(o);
        l->tail = PS2_ADDR(o);
    }
    l->count++;
}
u8 *func_002B49A0(u8 *a0, s32 a1, s32 a2) {
    s32 t0;
    s32 t1;
    u8 *g;
    u8 *n;
    u8 *o;
    LList_2b49a0 *l;
    if (av1_fn_002a27e0(a0, &t0, &t1) == 0) return 0;
    g = av1_g_00441578;
    l = (LList_2b49a0 *)g;
    n = (u8 *)alloc_2b49a0((Pool_2b49a0 *)(g + 0x10));
    o = 0;
    if (n != 0) o = av1_fn_002b5250(n);
    if (o == 0) return 0;
    append_2b49a0(l, (LNode_2b49a0 *)o);
    if (o == 0) return 0;
    av1_fn_002b53f0(o, av1_fn_002a43f8(t0, t1), t0, a1, a2);
    return o;
}
